'use strict';

const fs=require('fs');
const vm=require('vm');
const assert=require('assert');

let time=0,allowed=true,track='spotify:track:A',paused=false,speed=30;
let attempts=0,skips=0;
const reports=[],intervals=[];
const sgf={state:{downloads:true,speedSupported:true,speedImmediate:true,playbackSpeed:30},
    send(k,v){reports.push(k+':'+v);}};
const context={
  window:{__SoggfyClassic:sgf},
  setInterval(fn,ms){intervals.push({fn,ms});return intervals.length;},
  console
};
vm.runInNewContext(fs.readFileSync('native/ui/classic_recovery.js','utf8'),context,
    {filename:'classic_recovery.js'});

const state=()=>({item:{uri:track,duration:150000},isPaused:paused});
const monitor=sgf.createPlaybackRecoveryMonitor({
    now:()=>time,getState:state,allowed:()=>allowed,speed:()=>speed,
    async reset(){attempts++;return true;},
    async skip(){skips++;},
    report:(action,uri)=>reports.push(action+':'+uri)
});
async function tick(t){time=t;await monitor.tick();}
(async()=>{
  await tick(0);
  await tick(17000);
  assert.strictEqual(attempts,0,'No premature retry during accelerated playback');
  await tick(18000);
  assert.strictEqual(attempts,1,'First stalled-track retry after grace period');
  assert.strictEqual(skips,0);

  // The recovery must not reset the track immediately again.
  await tick(18001);
  assert.strictEqual(attempts,1);

  await tick(36000);
  assert.strictEqual(attempts,2,'Second retry after a fresh grace period');
  await tick(54000);
  assert.strictEqual(skips,1,'Repeatedly stuck track falls back to Next');
  await tick(90000);
  assert.strictEqual(skips,1,'Only one skip per track identity');

  track='spotify:track:B';
  await tick(91000);
  assert.strictEqual(monitor.snapshot().attempts,0,'New track starts with fresh retry budget');

  paused=true;
  await tick(125000);
  await tick(160000);
  assert.strictEqual(attempts,2,'Intentional pause cannot cause retries');
  assert.strictEqual(skips,1);
  paused=false;
  await tick(160500);
  assert.strictEqual(attempts,2,'Resume does not immediately retry after a pause');
  await tick(178500);
  assert.strictEqual(attempts,3,'Stall after resuming can be retried');

  allowed=false;
  await tick(180000);
  assert.strictEqual(monitor.snapshot().uri,'','Disabling downloads suspends and clears monitor');
  await tick(240000);
  assert.strictEqual(skips,1);

  allowed=true;
  track='spotify:track:C';
  await tick(250000);
  track='spotify:track:D';
  await tick(251000);
  assert.strictEqual(attempts,3,'Normal track changes never trigger recovery');

  // A failed requeue must not retry endlessly and should move forward once.
  const failures=sgf.createPlaybackRecoveryMonitor({
    now:()=>time,getState:state,allowed:()=>true,speed:()=>30,
    reset:async()=>false,skip:async()=>{skips++},report:()=>{}
  });
  await failures.tick();
  time+=18000;
  await failures.tick();
  assert.strictEqual(skips,2,'Failed requeue advances instead of hanging');
  time+=18000;
  await failures.tick();
  assert.strictEqual(skips,2,'Failed requeue does not repeatedly skip');

  // Same-URI replays are distinct playback instances. A successful retry may
  // create a fresh ID, which starts a clean retry budget without skipping.
  let instanceTime=0,instance='1'.repeat(32),instanceRetries=0,instanceSkips=0;
  const instanceState=()=>({item:{uri:'spotify:track:replay',duration:100000},
    playbackId:instance,is_playing:true,is_paused:false});
  const instanceMonitor=sgf.createPlaybackRecoveryMonitor({
    now:()=>instanceTime,getState:instanceState,allowed:()=>true,speed:()=>30,
    reset:async()=>{instanceRetries++;instance='2'.repeat(32);return true;},
    skip:async()=>{instanceSkips++;},report:()=>{}
  });
  await instanceMonitor.tick();instanceTime=18000;await instanceMonitor.tick();
  assert.strictEqual(instanceRetries,1,'Same-URI instance can receive its first bounded retry');
  assert.strictEqual(instanceSkips,0,'Successful same-URI replay is not skipped');
  assert.strictEqual(instanceMonitor.snapshot().playbackId,'2'.repeat(32),
    'Successful retry adopts its new exact playback ID');
  assert.strictEqual(instanceMonitor.snapshot().attempts,0,
    'A replacement playback instance gets a fresh retry budget');

  // If an unsuccessful async retry observes a replacement instance, its stale
  // fallback Next action must be abandoned even when the URI is unchanged.
  let raceTime=0,raceInstance='3'.repeat(32),raceRetries=0,raceSkips=0;
  const raceState=()=>({item:{uri:'spotify:track:replay',duration:100000},
    playbackId:raceInstance,is_playing:true,is_paused:false});
  const raceMonitor=sgf.createPlaybackRecoveryMonitor({
    now:()=>raceTime,getState:raceState,allowed:()=>true,speed:()=>30,
    reset:async()=>{raceRetries++;raceInstance='4'.repeat(32);return false;},
    skip:async()=>{raceSkips++;},report:()=>{}
  });
  await raceMonitor.tick();raceTime=18000;await raceMonitor.tick();
  assert.strictEqual(raceRetries,1,'Stalled instance retry was attempted');
  assert.strictEqual(raceSkips,0,'New same-URI playback instance blocks stale fallback Next');
  assert.strictEqual(raceMonitor.snapshot().playbackId,'4'.repeat(32),
    'Monitor rebinds after detecting the replacement instance');
  const invalidInstance=sgf.readRecoveryState({item:{uri:'spotify:track:invalid'},
    playbackId:'0'.repeat(32),is_playing:true,is_paused:false});
  assert.strictEqual(invalidInstance.playbackId,'','Null playback IDs are not trusted');

  // Select exactly one transport API by availability. Spotify's primary
  // skipToNext may complete successfully while returning undefined; that must
  // not trigger the secondary Spicetify Next action as well.
  let primarySkips=0,fallbackSkips=0,defaultTime=0;
  sgf.player={skipToNext(){primarySkips++;}};
  context.window.Spicetify={Player:{next(){fallbackSkips++;}}};
  const defaultSkipMonitor=sgf.createPlaybackRecoveryMonitor({
    now:()=>defaultTime,getState:state,allowed:()=>true,speed:()=>30,
    reset:async()=>false,report:()=>{}
  });
  await defaultSkipMonitor.tick();defaultTime=18000;await defaultSkipMonitor.tick();
  assert.strictEqual(primarySkips,1,'Available PlayerAPI skip is called once');
  assert.strictEqual(fallbackSkips,0,'Undefined PlayerAPI return does not double-skip');

  sgf.player={};
  const fallbackMonitor=sgf.createPlaybackRecoveryMonitor({
    now:()=>defaultTime,getState:state,allowed:()=>true,speed:()=>30,
    reset:async()=>false,report:()=>{}
  });
  defaultTime+=18000;await fallbackMonitor.tick();defaultTime+=18000;
  await fallbackMonitor.tick();
  assert.strictEqual(primarySkips,1,'Unavailable PlayerAPI is not called');
  assert.strictEqual(fallbackSkips,1,'Secondary Next is used only when PlayerAPI is absent');

  sgf.installPlaybackStallRecovery();
  assert(intervals.some(i=>i.ms===1500),'Watchdog installed only after player initialization');
  console.log('PASS: accelerated stalled-track retries, bounded skip, pause safety and normal transitions');
})().catch(e=>{console.error(e);process.exitCode=1;});
