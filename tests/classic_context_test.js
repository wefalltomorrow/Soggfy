'use strict';
const assert=require('assert'),fs=require('fs'),vm=require('vm');

function harness({route='/playlist/routerId',documentPath='/index.html',historyAvailable=true,initiallyIgnored=false,menuPresent=true,headerTitle=''}={}){
 let observer,contextMenuListener,clickListener,generated=0,generatedUri,closed=false,ignored=initiallyIgnored;
 const ignoredCalls=[],messages=[],sends=[];
 const inserted=[];
 function makeItem(){
  const span={textContent:''};
  const button={classList:{remove(){}},onclick:null};
  const item={textContent:'Existing action',span,button,
   closest(selector){return selector==='li'?this:null;},
   cloneNode(){return makeItem();},
   querySelector(selector){
    if(selector==='span')return span;
    if(selector==='button')return button;
    return null;
   },
   insertAdjacentElement(position,node){assert.strictEqual(position,'afterend');inserted.push(node);}
  };
  return item;
 }
 const reference=makeItem();
 const menu={__sgfHandled:false,
  querySelector(selector){return selector==='button,[role="menuitem"]'?reference:null;},
  querySelectorAll(){return [];},
  closest(){return {remove(){closed=true;}};}
 };
 const document={body:{},
  addEventListener(name,listener,capture){
   if(!capture)return;
   if(name==='contextmenu')contextMenuListener=listener;
   if(name==='click')clickListener=listener;
  },
  querySelector(selector){return selector==='main h1'&&headerTitle?{textContent:headerTitle}:null;},
  querySelectorAll(){return menuPresent?[menu]:[];}
 };
 const window={};
 if(historyAvailable)window.Spicetify={Platform:{History:{location:{pathname:route}}}};
 const currentRoute=()=>window.Spicetify?.Platform?.History?.location?.pathname||documentPath;
 const sgf={state:{liftQueue:false},Icons:{},
  hasM3UContext:uri=>/^spotify:(playlist|album):[A-Za-z0-9]+$/.test(uri||'')||
   ['/playlist/','/album/'].some(prefix=>currentRoute().includes(prefix)),
  generateM3U:uri=>{generated++;generatedUri=uri;},
  trackInfoFromRows:()=>[],isIgnored:()=>ignored,
  setIgnoredMany:(uris,value)=>{ignoredCalls.push({uris,value});ignored=value;},
  currentState:()=>null,send:(...args)=>sends.push(args),notify:message=>messages.push(message),
  parseHtml(){return {innerHTML:'',getAttribute:()=>null};}
 };
 window.__SoggfyClassic=sgf;
 class MutationObserver{constructor(callback){observer=callback;}observe(){}}
 vm.runInNewContext(fs.readFileSync('native/ui/classic_context.js','utf8'),{
  window,document,location:{pathname:documentPath},MutationObserver,setTimeout(fn){fn();}
 });
 return {menu,inserted,runObserver:()=>observer(),contextMenuListener,clickListener,
  generated:()=>generated,generatedUri:()=>generatedUri,ignoredCalls,messages,sends,closed:()=>closed};
}

const playlist=harness();
playlist.contextMenuListener({target:{closest:()=>null,parentElement:null}});
playlist.runObserver();
assert.deepStrictEqual(playlist.inserted.map(item=>item.span.textContent),
 ['Generate M3U','Ignore playlist'],
 'router-backed playlist context menu offers M3U and playlist ignore actions');
playlist.inserted[0].button.onclick({preventDefault(){},stopPropagation(){}});
assert.strictEqual(playlist.generated(),1,'Generate M3U invokes the export action');
assert.strictEqual(playlist.generatedUri(),'spotify:playlist:routerId','route-backed menu passes its collection identity');
assert.strictEqual(playlist.closed(),true,'the selected context menu closes');
playlist.inserted[1].button.onclick({preventDefault(){},stopPropagation(){}});
assert.deepStrictEqual(JSON.parse(JSON.stringify(playlist.ignoredCalls)),[{
 uris:['spotify:playlist:routerId'],value:true
}],'router-backed collection ignore action targets the playlist URI');
assert.deepStrictEqual(JSON.parse(JSON.stringify(playlist.sends)),[['ignore_current','0']],
 'ignore action refreshes the current-track state after changing the collection');
assert.deepStrictEqual(playlist.messages,['Ignored playlist']);

const alreadyIgnored=harness({initiallyIgnored:true});
alreadyIgnored.contextMenuListener({target:{closest:()=>null,parentElement:null}});
alreadyIgnored.runObserver();
assert(alreadyIgnored.inserted.some(item=>item.span.textContent==='Unignore playlist'),
 'an ignored router-backed collection offers Unignore');
alreadyIgnored.inserted.find(item=>item.span.textContent==='Unignore playlist')
 .button.onclick({preventDefault(){},stopPropagation(){}});
assert.deepStrictEqual(JSON.parse(JSON.stringify(alreadyIgnored.ignoredCalls)),[{
 uris:['spotify:playlist:routerId'],value:false
}],'unignore action clears the playlist ignore state');
assert.deepStrictEqual(alreadyIgnored.messages,['Unignored playlist']);

const fallback=harness({route:'',historyAvailable:false,documentPath:'/album/fallbackId'});
fallback.contextMenuListener({target:{closest:()=>null,parentElement:null}});
fallback.runObserver();
assert.deepStrictEqual(fallback.inserted.map(item=>item.span.textContent),
 ['Generate M3U','Ignore album'],
 'document pathname remains a fallback when Spicetify history is unavailable');
fallback.inserted[1].button.onclick({preventDefault(){},stopPropagation(){}});
assert.deepStrictEqual(JSON.parse(JSON.stringify(fallback.ignoredCalls)),[{
 uris:['spotify:album:fallbackId'],value:true
}],'document-path fallback supplies the correct album URI');

const unrelated=harness({route:'',documentPath:'/index.html'});
unrelated.contextMenuListener({target:{closest:()=>null,parentElement:null}});
unrelated.runObserver();
assert.strictEqual(unrelated.inserted.length,0,'an unrelated embedded index menu gains no collection actions');

const clickedPlaylist=harness({route:'',documentPath:'/index.html'});
const clickedButton={getAttribute:name=>name==='aria-label'?'More options for Clicked playlist':null};
const clickedTarget={
 closest:selector=>selector==='button,[role="button"]'?clickedButton:null,
 parentElement:null,
 '__reactProps$test':{contextUri:'spotify:playlist:clickedId'}
};
clickedPlaylist.clickListener({target:clickedTarget});
clickedPlaylist.runObserver();
assert.deepStrictEqual(clickedPlaylist.inserted.map(item=>item.span.textContent),
 ['Generate M3U','Ignore playlist'],
 'a playlist menu opened by click uses its React context when the document and router stay at index.html');
clickedPlaylist.inserted[0].button.onclick({preventDefault(){},stopPropagation(){}});
assert.strictEqual(clickedPlaylist.generatedUri(),'spotify:playlist:clickedId',
 'click-backed menu passes the playlist identity to the M3U exporter');

const playlistHeader=harness({route:'',documentPath:'/index.html',headerTitle:'Tunes'});
const headerButton={getAttribute:name=>name==='aria-label'?'More options for Tunes':null};
const headerTarget={
 closest:selector=>selector==='button,[role="button"]'?headerButton:null,
 parentElement:null,
 '__reactProps$test':{contextUri:'spotify:playlist:headerId',uri:'spotify:track:nowPlayingId'}
};
playlistHeader.clickListener({target:headerTarget});
playlistHeader.runObserver();
assert.deepStrictEqual(playlistHeader.inserted.map(item=>item.span.textContent),
 ['Generate M3U','Ignore playlist'],
 'playlist-header action prefers its collection context over a nested now-playing track URI');
playlistHeader.inserted[0].button.onclick({preventDefault(){},stopPropagation(){}});
assert.strictEqual(playlistHeader.generatedUri(),'spotify:playlist:headerId',
 'playlist-header M3U action passes the collection URI, not the current track URI');

console.log('PASS: router-backed Classic context actions, ignore/unignore and pathname fallback');
