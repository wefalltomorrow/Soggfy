#include "../native/ogg_history_core.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstring>
#include <cmath>
using namespace history;
static void check(bool value, const char* name) {
    if (!value) { std::fprintf(stderr, "FAIL: %s\n", name); std::exit(1); }
}
static void put(std::vector<uint8_t>& v, unsigned at, uint64_t n, unsigned count) {
    for(unsigned i=0;i<count;i++) v[at+i] = uint8_t(n >> (i*8));
}
// Fixture CRC is deliberately independent of the production implementation.
static void checksum(std::vector<uint8_t>& v) {
    put(v,22,0,4); uint32_t crc=0;
    for (auto b : v) { crc ^= uint32_t(b)<<24;
        for(int i=0;i<8;i++) crc = crc&0x80000000 ? (crc<<1)^0x04c11db7 : crc<<1;
    } put(v,22,crc,4);
}
static std::vector<uint8_t> page(uint32_t seq, uint8_t flags, int64_t samples,
                                 bool vorbis = false) {
    std::vector<uint8_t> v(58,0); std::memcpy(v.data(),"OggS",4);
    v[5]=flags; put(v,6,uint64_t(samples),8); put(v,14,1234,4); put(v,18,seq,4);
    v[26]=1; v[27]=30;
    if(vorbis) { std::memcpy(v.data()+28,"\x01vorbis",7); v[39]=2; put(v,40,44100,4); }
    checksum(v); return v;
}
static Result push(Stream& s, const std::vector<uint8_t>& v) { return s.Push(v.data(),v.size()); }
int main() {
    auto first=page(1,2,0,true), middle=page(2,0,44100), end=page(3,4,88200);
    Page p; check(ParsePage(first.data(),first.size(),p),"valid Ogg CRC accepted");
    check(p.vorbis_start && p.rate==44100 && p.channels==2,"Vorbis identification parsed");
    auto bad=first; bad.back()^=1;
    check(!ParsePage(bad.data(),bad.size(),p),"bad CRC rejected");
    check(!ParsePage(first.data(),first.size()-1,p),"truncated page rejected");
    Stream s; check(push(s,page(0,2,0))==Result::Ignore,"custom Spotify page ignored");
    check(push(s,first)==Result::Begin,"first Vorbis sequence may be one");
    check(push(s,middle)==Result::Append,"contiguous page appended");
    check(push(s,end)==Result::Complete && s.pages==3 && s.Duration()==2,"EOS publishes full stream");
    Stream replay; check(push(replay,first)==Result::Begin,"replay fixture begins");
    check(push(replay,middle)==Result::Append,"replay fixture advances");
    check(push(replay,middle)==Result::Replay && replay.active && replay.pages==2,
          "duplicate current Ogg page is ignored without invalidating capture");
    check(push(replay,first)==Result::Replay && replay.active && replay.pages==2,
          "replayed Vorbis BOS is ignored without restarting capture");
    check(push(replay,end)==Result::Complete && replay.pages==3 && replay.Duration()==2,
          "capture completes after harmless page replays");
    Stream gap; push(gap,first);
    check(push(gap,end)==Result::Invalid && !gap.complete,"page gap cannot publish");
    Stream partial; check(push(partial,middle)==Result::Ignore,"partial listen without BOS ignored");
    Stream corrupt; push(corrupt,first);
    check(push(corrupt,bad)==Result::Invalid,"CRC failure invalidates stream");
    Stream backwards; push(backwards,first); push(backwards,middle);
    check(push(backwards,page(3,4,100))==Result::Invalid,"backward granule rejected");
    Listen listen; listen.Observe("one",0,10,true,0);
    for(int i=1;i<10;i++) check(listen.Observe("one",i,10,true,i).empty(),"read-ahead not a completed listen");
    check(listen.Observe("two",0,10,true,10)=="one","natural track completion retained");
    Listen skip; skip.Observe("one",0,10,true,0); skip.Observe("one",4,10,true,4);
    check(skip.Observe("two",0,10,true,5).empty(),"skipped track rejected");
    Listen seek; seek.Observe("one",0,10,true,0); seek.Observe("one",8,10,true,1);
    seek.Observe("one",9,10,true,2);
    check(seek.Observe("two",0,10,true,3).empty(),"seek cannot manufacture full listen");
    Listen halfway; halfway.Observe("one",5,10,true,0);
    check(!halfway.eligible && halfway.reject==ListenReject::StartTooLate &&
          std::string(ListenRejectName(halfway.reject))=="start_too_late",
          "starting halfway exposes start-too-late diagnostic");
    halfway.Observe("one",9,10,true,4);
    check(halfway.Observe("two",0,10,true,5).empty(),"starting halfway rejected");
    Listen delayed_metadata; delayed_metadata.Observe("one",0,10,true,0);
    for(int i=1;i<10;i++) delayed_metadata.Observe("one",i,10,true,i);
    delayed_metadata.Observe("one",9.7,10,true,9.7);
    delayed_metadata.Observe("one",0.2,20,true,10.2);
    check(delayed_metadata.Observe("two",0.6,20,true,10.6)=="one",
          "timeline may switch before media title at natural end");
    Listen tail_skip; tail_skip.Observe("one",0,10,true,0);
    for(int i=1;i<10;i++) tail_skip.Observe("one",i,10,true,i);
    tail_skip.Observe("one",9.3,10,true,9.3);
    check(tail_skip.Observe("two",0,10,true,9.4).empty(),"skipping the final fraction is incomplete");
    Listen ended; ended.Observe("one",0,10,true,0);
    for(int i=1;i<10;i++) ended.Observe("one",i,10,true,i);
    check(ended.Observe("one",10,10,false,10)=="one","last track completes without next song");
    Listen delayed_terminal_position;
    delayed_terminal_position.Observe("one",0,206.36,true,0);
    for(int second=1;second<=205;second++)
        delayed_terminal_position.Observe("one",second,206.36,true,second);
    check(delayed_terminal_position.Observe("one",205.582,206.36,false,206.064).empty() &&
          delayed_terminal_position.near_end_pause_pending,
          "near-end stop with lagging position waits for confirmation");
    check(delayed_terminal_position.Observe("one",206.108,206.36,false,206.590)=="one",
          "paused endpoint correction completes the captured listen");
    Listen transition_after_near_end_pause;
    transition_after_near_end_pause.Observe("one",0,10,true,0);
    for(int second=1;second<=9;second++)
        transition_after_near_end_pause.Observe("one",second,10,true,second);
    check(transition_after_near_end_pause.Observe("one",9.7,10,false,9.7).empty() &&
          transition_after_near_end_pause.near_end_pause_pending,
          "near-end pause waits for confirmation before completing");
    check(transition_after_near_end_pause.Observe("two",0,10,true,10.2)=="one",
          "next identity preserves a confirmed near-end pause");
    Listen live_boundary_transition;
    live_boundary_transition.Observe("one",0,318,true,0);
    for(int second=1;second<=317;second++)
        live_boundary_transition.Observe("one",second,318,true,second);
    live_boundary_transition.Observe("one",317.081,318,true,317.081);
    check(live_boundary_transition.Observe("one",317.606,318,false,317.612).empty() &&
          live_boundary_transition.near_end_pause_pending,
          "live terminal sample records a near-end pause");
    check(live_boundary_transition.Observe("two",0.6,343,true,318.6,1,true)=="one",
          "track transition accepts the observed 394 ms terminal lag");
    Listen projected_pause_transition;
    projected_pause_transition.Observe("one",0,232.946,true,0);
    for(int second=1;second<=232;second++)
        projected_pause_transition.Observe("one",second,232.946,true,second);
    projected_pause_transition.Observe("one",232.114,232.946,true,232.114);
    check(projected_pause_transition.Observe("one",232.399,232.946,false,232.630).empty() &&
          projected_pause_transition.near_end_pause_pending,
          "Wild Ones paused sample waits for identity confirmation");
    check(projected_pause_transition.Observe("two",0.701,211.204,true,233.2)=="one",
          "Wild Ones 547 ms lag is confirmed by its close projected endpoint");
    Listen near_exact_projected_pause_transition;
    near_exact_projected_pause_transition.Observe("one",0,215.492,true,0);
    for(int second=1;second<=214;second++)
        near_exact_projected_pause_transition.Observe("one",second,215.492,true,second);
    near_exact_projected_pause_transition.Observe("one",214.416,215.492,true,214.416);
    near_exact_projected_pause_transition.Observe("one",214.943,215.492,true,214.943);
    check(near_exact_projected_pause_transition.Observe("one",214.990,215.492,false,215.475).empty() &&
          near_exact_projected_pause_transition.near_end_pause_pending,
          "Promised Land near-end pause waits for its next identity");
    near_exact_projected_pause_transition.Observe("one",214.686,215.492,false,216.006);
    check(near_exact_projected_pause_transition.Observe("two",0.487,293.960,true,216.521,1,true)=="one",
          "Promised Land 485 ms sample lag is confirmed by a near-exact endpoint projection");
    Listen advancing_paused_timeline;
    advancing_paused_timeline.Observe("one",0,211.204,true,0);
    for(int second=1;second<=210;second++)
        advancing_paused_timeline.Observe("one",second,211.204,true,second);
    advancing_paused_timeline.Observe("one",210.267,211.204,true,210.267);
    check(advancing_paused_timeline.Observe("one",210.307,211.204,false,210.798).empty() &&
          advancing_paused_timeline.near_end_pause_pending,
          "Time Adventure lagging terminal pause waits for more evidence");
    advancing_paused_timeline.Observe("one",210.436,211.204,false,211.314);
    check(advancing_paused_timeline.near_end_pause_advanced &&
          advancing_paused_timeline.Observe("two",0.638,240.120,true,212.0)=="one",
          "Time Adventure paused timeline advance confirms its 768 ms lag");
    Listen delayed_paused_endpoint;
    delayed_paused_endpoint.Observe("one",0,200,true,0);
    for(int second=1;second<=198;second++)
        delayed_paused_endpoint.Observe("one",second,200,true,second);
    delayed_paused_endpoint.Observe("one",198.55,200,true,198.55);
    check(delayed_paused_endpoint.Observe("one",199.077,200,false,199.081).empty() &&
          delayed_paused_endpoint.near_end_pause_pending,
          "paused terminal clock lag under one second is retained for confirmation");
    check(delayed_paused_endpoint.Observe("one",199.605,200,false,199.613).empty(),
          "late paused endpoint remains pending until the next track identity");
    check(delayed_paused_endpoint.Observe("two",0.684,205.212,true,200.159,1,true)=="one",
          "confirmed paused endpoint completes on the following track transition");
    Listen delayed_identity_after_near_end_pause;
    delayed_identity_after_near_end_pause.Observe("one",0,10,true,0);
    for(int second=1;second<=9;second++)
        delayed_identity_after_near_end_pause.Observe("one",second,10,true,second);
    delayed_identity_after_near_end_pause.Observe("one",9.7,10,true,9.7);
    check(delayed_identity_after_near_end_pause.Observe("one",9.087,10,false,10.231).empty() &&
          delayed_identity_after_near_end_pause.near_end_pause_pending &&
          delayed_identity_after_near_end_pause.Observe("one",9.613,10,false,10.762).empty(),
          "near-end pause remains unconfirmed while the final media sample trails");
    check(delayed_identity_after_near_end_pause.Observe("two",0.6,10,true,11.85,1,true)=="one",
          "track identity arriving 1.6 seconds after a confirmed near-end pause completes it");
    Listen early_near_end_pause;
    early_near_end_pause.Observe("one",0,10,true,0);
    for(int second=1;second<=9;second++)
        early_near_end_pause.Observe("one",second,10,true,second);
    check(early_near_end_pause.Observe("one",9.4,10,false,9.412).empty() &&
          early_near_end_pause.near_end_pause_pending &&
          early_near_end_pause.Observe("two",0,10,true,10.4,1,true).empty(),
          "a pause with 600 ms remaining is not completed without final-position confirmation");
    Listen expired_near_end_pause;
    expired_near_end_pause.Observe("one",0,10,true,0);
    for(int second=1;second<=9;second++)
        expired_near_end_pause.Observe("one",second,10,true,second);
    expired_near_end_pause.Observe("one",9.7,10,false,9.7);
    check(expired_near_end_pause.Observe("two",0,10,true,11.8).empty(),
          "stale near-end pause cannot complete after its confirmation window");
    Listen unconfirmed_terminal_position;
    unconfirmed_terminal_position.Observe("one",0,206.36,true,0);
    for(int second=1;second<=205;second++)
        unconfirmed_terminal_position.Observe("one",second,206.36,true,second);
    check(unconfirmed_terminal_position.Observe("one",205.582,206.36,false,206.064).empty() &&
          unconfirmed_terminal_position.near_end_pause_pending,
          "projected terminal clock does not complete a trailing paused sample");
    check(unconfirmed_terminal_position.Observe("one",205.582,206.36,false,206.590).empty() &&
          unconfirmed_terminal_position.Observe("two",0,180,true,207).empty(),
          "near-end pause without endpoint confirmation is not completed");

    Listen fast_late_poll;
    fast_late_poll.Observe("fast",25,200,true,0.5,50);
    check(fast_late_poll.eligible && std::fabs(fast_late_poll.start_time)<0.001,
          "50x first poll may arrive 25 media seconds after natural start");

    Listen fast;
    fast.Observe("fast",0,200,true,0,50);
    for(int i=1;i<=7;i++)
        check(fast.Observe("fast",i*25,200,true,i*0.5,50).empty(),
              "50x playback advances without false seek rejection");
    check(fast.Observe("next",0,180,true,4.0,50)=="fast",
          "50x natural transition completes between media polls");

    Listen fast_reset;
    fast_reset.Observe("fast",0,200,true,0,50);
    for(int i=1;i<=7;i++) fast_reset.Observe("fast",i*25,200,true,i*0.5,50);
    check(fast_reset.Observe("fast",0.2,180,true,4.0,50).empty() && fast_reset.transient,
          "50x timeline reset before title is retained as transient");
    check(fast_reset.Observe("next",20,180,true,4.4,50)=="fast",
          "50x delayed title transition completes previous listen");

    Listen fast_seek;
    fast_seek.Observe("fast",0,200,true,0,50);
    fast_seek.Observe("fast",100,200,true,0.5,50);
    check(!fast_seek.eligible && fast_seek.reject==ListenReject::PositionAhead,
          "50x forward seek exposes position-ahead diagnostic");

    Listen rewind;
    rewind.Observe("one",0,100,true,0,10);
    rewind.Observe("one",10,100,true,1,10);
    rewind.Observe("one",0,100,true,2,10);
    check(!rewind.eligible && rewind.reject==ListenReject::PositionRewind,
          "backward seek exposes rewind diagnostic");

    Listen duration_change;
    duration_change.Observe("one",0,20,true,0);
    duration_change.Observe("one",1,25,true,1);
    check(!duration_change.eligible && duration_change.reject==ListenReject::DurationChanged,
          "duration mismatch exposes duration diagnostic");

    Listen clock_gap;
    clock_gap.Observe("one",0,20,true,0);
    clock_gap.Observe("one",1,20,true,4);
    check(!clock_gap.eligible && clock_gap.reject==ListenReject::ClockDiscontinuity,
          "long media polling gap exposes clock diagnostic");

    std::puts("PASS: Ogg integrity, complete-listen cases and diagnostics");
}
