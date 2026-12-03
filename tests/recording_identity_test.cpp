#include "../native/recording_identity.h"
#include <cassert>
#include <iostream>
using namespace history;
static void le(std::vector<unsigned char>& b,size_t n){for(unsigned i=0;i<4;++i)b.push_back(static_cast<unsigned char>(n>>(i*8)));}
static std::vector<unsigned char> id3_frame(const std::string& id,const std::vector<unsigned char>& payload,unsigned version=3) {
    std::vector<unsigned char> frame(id.begin(),id.end());const size_t size=payload.size();
    if(version==4)for(int shift=21;shift>=0;shift-=7)frame.push_back(static_cast<unsigned char>((size>>shift)&127));
    else for(int shift=24;shift>=0;shift-=8)frame.push_back(static_cast<unsigned char>((size>>shift)&255));
    frame.insert(frame.end(),{0,0});frame.insert(frame.end(),payload.begin(),payload.end());return frame;
}
static std::vector<unsigned char> id3(const std::vector<unsigned char>& frames,unsigned version=3) {
    std::vector<unsigned char> tag{'I','D','3',static_cast<unsigned char>(version),0,0};
    const size_t size=frames.size();for(int shift=21;shift>=0;shift-=7)tag.push_back(static_cast<unsigned char>((size>>shift)&127));
    tag.insert(tag.end(),frames.begin(),frames.end());return tag;
}
static std::vector<unsigned char> comm(unsigned encoding,const std::string& description,const std::string& value) {
    std::vector<unsigned char> payload{static_cast<unsigned char>(encoding),'e','n','g'};
    if(encoding==0||encoding==3) {
        payload.insert(payload.end(),description.begin(),description.end());payload.push_back(0);
        payload.insert(payload.end(),value.begin(),value.end());
    } else {
        const bool little=encoding==1;
        auto unit=[&](unsigned c){payload.push_back(static_cast<unsigned char>(little?c&255:c>>8));payload.push_back(static_cast<unsigned char>(little?c>>8:c&255));};
        if(encoding==1){payload.push_back(little?255:254);payload.push_back(little?254:255);}
        for(unsigned char c:description)unit(c);
        unit(0);
        if(encoding==1){payload.push_back(little?255:254);payload.push_back(little?254:255);}
        for(unsigned char c:value)unit(c);
    }
    return payload;
}
static std::vector<unsigned char> txxx(const std::string& description,const std::string& value) {
    std::vector<unsigned char> payload{0};
    payload.insert(payload.end(),description.begin(),description.end());payload.push_back(0);
    payload.insert(payload.end(),value.begin(),value.end());payload.push_back(0);return payload;
}
static std::vector<unsigned char> flac(const std::vector<std::string>& fields) {
    std::vector<unsigned char> comments;le(comments,0);le(comments,fields.size());
    for(const auto& f:fields){le(comments,f.size());comments.insert(comments.end(),f.begin(),f.end());}
    std::vector<unsigned char> b{'f','L','a','C',0,0,0,34};b.resize(42);
    b[8]=b[10]=16;
    const uint64_t info=(uint64_t(44100)<<44)|(uint64_t(1)<<41)|(uint64_t(15)<<36)|44100;
    for(unsigned i=0;i<8;++i)b[18+i]=static_cast<unsigned char>(info>>((7-i)*8));
    b.insert(b.end(),{132,static_cast<unsigned char>(comments.size()>>16),static_cast<unsigned char>(comments.size()>>8),static_cast<unsigned char>(comments.size())});
    b.insert(b.end(),comments.begin(),comments.end());return b;
}
int main() {
    const std::string a="spotify:track:"+std::string(22,'A'),b="spotify:track:"+std::string(22,'B');
    auto bytes=flac({"TITLE=東京","SPOTIFY_URI="+a});
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==a);
    for(size_t n=0;n<bytes.size();++n)assert(ParseRecordingIdentity(bytes.data(),n).state==IdentityState::Unknown);
    bytes=flac({"SPOTIFY_URI="+a,"SPOTIFY_URI="+b});
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    bytes=flac({"spotify_uri="+a,"SPOTIFY_URI="+a});
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==a);
    bytes=flac({"SPOTIFY_URI=spotify:track:short"});
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    bytes=flac({"TITLE=SPOTIFY_URI="+a});
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Untagged);
    bytes=flac({});bytes.insert(bytes.end(),a.begin(),a.end());
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Untagged);
    bytes=flac({"SPOTIFY_URI="+a});bytes[46]=255;
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    assert(!ValidSpotifyUri("spotify:track:"+std::string(21,'A')+"/","track"));
    for(bool little:{false,true}) {
        std::vector<unsigned char> payload{1};
        payload.push_back(little?255:254);payload.push_back(little?254:255);
        std::string text="SPOTIFY_URI";text+='\0';text+=a;
        for(unsigned char c:text){payload.push_back(little?c:0);payload.push_back(little?0:c);}
        bytes={'I','D','3',3,0,0,0,0,0,0,'T','X','X','X',0,0,0,0,0,0};
        const size_t length=10+payload.size();
        for(unsigned i=0;i<4;++i){bytes[9-i]=static_cast<unsigned char>((length>>(7*i))&127);bytes[17-i]=static_cast<unsigned char>(payload.size()>>(8*i));}
        bytes.insert(bytes.end(),payload.begin(),payload.end());
        assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==a);
        for(size_t n=0;n<bytes.size();++n)assert(ParseRecordingIdentity(bytes.data(),n).state==IdentityState::Unknown);
        bytes[21]=0;bytes[22]=0;
        assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    }
    const std::string legacyId="4jvjzW7Hm0yK4LvvE0Paz9";
    const std::string legacyUri="spotify:track:"+legacyId;
    const std::string legacyUrl="https://open.spotify.com/track/"+legacyId;
    auto frame=id3_frame("TXXX",txxx("comment",legacyUrl));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==legacyUri);
    frame=id3_frame("TXXX",txxx("COMMENT","https://open.spotify.com/track/short"));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    frame=id3_frame("COMM",comm(0,"Comment",legacyUrl));
    bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==legacyUri);
    for(size_t n=0;n<bytes.size();++n)assert(ParseRecordingIdentity(bytes.data(),n).state==IdentityState::Unknown);
    frame=id3_frame("COMM",comm(3,"",legacyUrl+"?si=abc123&context=spotify%3Aalbum%3A"+std::string(22,'C')),4);
    bytes=id3(frame,4);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==legacyUri);
    const std::string episodeUrl="https://open.spotify.com/episode/"+std::string(22,'E');
    frame=id3_frame("COMM",comm(1,"Legacy",episodeUrl));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri=="spotify:episode:"+std::string(22,'E'));
    frame=id3_frame("COMM",comm(2,"Comment",legacyUrl));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).uri==legacyUri);
    frame=id3_frame("COMM",comm(0,"Comment","https://open.spotify.com/track/short"));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    frame=id3_frame("COMM",comm(0,"Comment",legacyUrl+"/extra"));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    frame=id3_frame("COMM",comm(0,"Comment",legacyUrl+"?si=%Q0"));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    frame=id3_frame("COMM",comm(0,"Comment","ordinary text"));bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Untagged);
    auto legacyFrame=id3_frame("COMM",comm(0,"Comment",legacyUrl));
    auto conflictingFrame=id3_frame("COMM",comm(0,"Other","https://open.spotify.com/track/"+std::string(22,'B')));
    legacyFrame.insert(legacyFrame.end(),conflictingFrame.begin(),conflictingFrame.end());bytes=id3(legacyFrame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    auto malformed=comm(0,"Comment",legacyUrl);malformed.erase(malformed.begin()+11);frame=id3_frame("COMM",malformed);bytes=id3(frame);
    assert(ParseRecordingIdentity(bytes.data(),bytes.size()).state==IdentityState::Unknown);
    std::cout<<"PASS: bounded structural identity, truncation, conflicting tags and payload spoofing\n";
}
