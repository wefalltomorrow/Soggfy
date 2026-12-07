// CEF keeps wrapper identity before its public C structure. Exercise the real
// interception code and MinHook without replacing client/handler objects.
#include "../native/metadata_bridge.cpp"
#include <cassert>
#include <cstdio>

// This fixture has no Spotify decoder module. Keep speed capability unavailable
// while exercising the real CEF interception and Classic UI message boundary.
namespace history {
bool PlaybackSpeedSupported() { return false; }
bool PlaybackSpeedImmediate() { return false; }
void ArmPlaybackSpeedRuntime() {}
}

template<class T> struct CefStorage {
    unsigned long long type=0x434546434c49454eULL;
    void* object=this;
    void* wrapper=this;
    T api{};
    CefStorage(){api.base.size=sizeof(T);}
};
namespace {
CefStorage<history::Display> display;
CefStorage<history::Load> load;
CefStorage<history::Browser> browser;
history::Client* expected_client=nullptr;
history::Client* received_client=nullptr;
int console_calls=0,loading_calls=0,end_calls=0,browser_releases=0;
int ReleaseBrowser(history::Base* self){assert(self==&browser.api.base);++browser_releases;return 0;}
__attribute__((noinline)) history::Display* OriginalDisplay(history::Client* self){assert(self==expected_client);return &display.api;}
__attribute__((noinline)) history::Load* OriginalLoad(history::Client* self){assert(self==expected_client);return &load.api;}
__attribute__((noinline)) int OriginalConsole(history::Display* self,history::Browser* b,int level,const history::String* text,const history::String* source,int line){
    assert(self==&display.api&&b==&browser.api&&level==2&&text&&source==nullptr&&line==17);
    ++console_calls;b->base.release(&b->base);return 9;
}
__attribute__((noinline)) void OriginalLoading(history::Load* self,history::Browser* b,int loading,int back,int forward){
    assert(self==&load.api&&b==&browser.api&&loading==1&&back==0&&forward==1);
    ++loading_calls;b->base.release(&b->base);
}
__attribute__((noinline)) void OriginalEnd(history::Load* self,history::Browser* b,history::Frame* f,int status){
    assert(self==&load.api&&b==&browser.api&&f==nullptr&&status==200);
    ++end_calls;b->base.release(&b->base);
}
int ReceiveBrowserClient(const void*,history::Client* client,const history::String*,const void*,void*,void*){received_client=client;return 1;}
history::Browser* ReceiveSyncClient(const void*,history::Client* client,const history::String*,const void*,void*,void*){received_client=client;return &browser.api;}
void* ReceiveViewClient(history::Client* client,const history::String*,const void*,void*,void*,void*){received_client=client;return &browser.api;}
}
int main(){
    // Classic M3U results remain retryable until the UI acknowledges them.
    history::QueueClassicM3UResponse("saved-1",history::ClassicM3UResult::Saved);
    history::QueueClassicM3UResponse("cancel-2",history::ClassicM3UResult::Canceled);
    history::QueueClassicM3UResponse("failed-3",history::ClassicM3UResult::Failed);
    assert(history::ui_m3u_responses.size()==3);
    assert(history::ui_m3u_responses.at("saved-1").message==std::string("saved-1")+char(29)+"saved");
    assert(history::ui_m3u_responses.at("cancel-2").message==std::string("cancel-2")+char(29)+"canceled");
    for(int i=0;i<static_cast<int>(history::kClassicM3UResponseLimit)-3;++i)
        assert(history::QueueClassicM3UResponse(std::to_string(i),history::ClassicM3UResult::Failed));
    assert(history::ui_m3u_responses.size()==history::kClassicM3UResponseLimit);
    assert(history::ui_m3u_responses.at("0").message==std::string("0")+char(29)+"failed");
    assert(history::PendingClassicM3UResponses().size()==history::kClassicM3UResponseLimit);
    assert(history::PendingClassicM3UResponses().size()==history::kClassicM3UResponseLimit);
    assert(!history::QueueClassicM3UResponse("overflow",history::ClassicM3UResult::Failed));
    assert(!history::ui_m3u_responses.count("overflow"));
    assert(history::AcknowledgeClassicM3UResponse("cancel-2"));
    assert(!history::AcknowledgeClassicM3UResponse("cancel-2"));
    assert(history::QueueClassicM3UResponse("replacement",history::ClassicM3UResult::Saved));
    history::ui_m3u_responses.at("saved-1").queued_at=0;
    history::PruneClassicM3UResponses(history::kClassicM3UResponseLifetimeMs+1);
    assert(!history::ui_m3u_responses.count("saved-1"));
    assert(history::ui_m3u_responses.size()==history::kClassicM3UResponseLimit-1);
    history::ui_m3u_responses.clear();
    // The acknowledgement route must stay live when the optional Classic UI is
    // disabled. Point the test settings at this isolated test directory.
    wchar_t module_path[MAX_PATH]{};
    assert(GetModuleFileNameW(GetModuleHandleW(nullptr),module_path,MAX_PATH)>0);
    wchar_t* module_slash=wcsrchr(module_path,L'\\');
    assert(module_slash);*module_slash=0;
    const std::wstring test_directory=module_path;
    const std::wstring test_ini=test_directory+L"\\SpotifyHistory.ini";
    assert(GetFileAttributesW(test_ini.c_str())==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND);
    assert(WritePrivateProfileStringW(L"Soggfy",L"Classic UI",L"0",test_ini.c_str()));
    assert(WritePrivateProfileStringW(L"To Disk",L"Save Location",test_directory.c_str(),test_ini.c_str()));
    assert(WritePrivateProfileStringW(L"To Disk",L"LogLevel",L"0",test_ini.c_str()));
    assert(WritePrivateProfileStringW(L"To Disk",L"Log",L"0",test_ini.c_str()));
    history::InitSettings(GetModuleHandleW(nullptr));
    assert(DeleteFileW(test_ini.c_str()));
    assert(!history::GetSettings().classic_ui);
    assert(history::QueueClassicM3UResponse("disabled-ui",history::ClassicM3UResult::Saved));
    wchar_t ack_message[]=L"SOGGFY_UI_V1:m3u_ack=disabled-ui";
    history::String ack{ack_message,wcslen(ack_message),nullptr};
    assert(history::ClassicUiMessage(&ack));
    assert(!history::ui_m3u_responses.count("disabled-ui"));
    const std::string header=std::string("test.m3u8")+char(31)+"Playlist"+char(30);
    const std::string row=std::string("10")+char(31)+"Artist"+char(31)+"Title"+char(31)+"C:/Music/song.flac";
    std::wstring suggested;std::string playlist;std::vector<history::ClassicM3UEntry> entries;
    assert(history::ParseClassicM3U(header+row,suggested,playlist,entries)&&entries.size()==1);
    entries.clear();
    assert(!history::ParseClassicM3U(header+row+char(30)+"malformed",suggested,playlist,entries));
    entries.clear();
    assert(!history::ParseClassicM3U(header+row+"\nforged",suggested,playlist,entries));
    // Current playback bypasses slow metadata enrichment and SMTC entirely.
    wchar_t current_message[]=L"FLOGGFY_PLAYBACK_V1:v=1&title=Next&artist=Artist&album=Album&uri=spotify:track:0000000000000000000001&duration=200&playback_quality=lossless";
    history::String current{current_message,wcslen(current_message),nullptr};
    assert(history::CurrentPlayback(&current));
    auto playing=history::ReadPlaybackQuality();
    assert(playing.title[0]==L'N' && playing.level==history::PlaybackLevel::Lossless);

    wchar_t episode_message[]=L"FLOGGFY_PLAYBACK_V1:v=1&title=Episode&uri=spotify:episode:0000000000000000000001&duration=4030&playback_quality=high";
    current={episode_message,wcslen(episode_message),nullptr};
    assert(history::CurrentPlayback(&current));
    playing=history::ReadPlaybackQuality();
    assert(playing.title[0]==L'E' && playing.level==history::PlaybackLevel::High);
    assert(playing.format==history::PlaybackFormat::Unknown);
    auto previous_episode=playing;
    previous_episode.format=history::PlaybackFormat::Ogg;
    previous_episode.rate=44100;
    history::PublishPlaybackQuality(previous_episode);
    wchar_t next_episode[]=L"FLOGGFY_PLAYBACK_V1:v=1&title=Episode&uri=spotify:episode:0000000000000000000002&duration=4030";
    current={next_episode,wcslen(next_episode),nullptr};
    assert(history::CurrentPlayback(&current));
    playing=history::ReadPlaybackQuality();
    assert(playing.identity!=previous_episode.identity && playing.title[0]==L'E');
    assert(playing.format==history::PlaybackFormat::Unknown && playing.level==history::PlaybackLevel::Unknown);

    wchar_t clear_message[]=L"FLOGGFY_PLAYBACK_V1:v=1";
    current={clear_message,wcslen(clear_message),nullptr};
    assert(history::CurrentPlayback(&current));
    assert(history::ReadPlaybackQuality().title[0]==0);
    const auto blocked_boundary=history::client_playback.Token();
    assert(blocked_boundary&1);
    wchar_t identity_message[]=L"FLOGGFY_PLAYBACK_V1:v=1&title=Next&artist=Artist&album=Album&uri=spotify:track:0000000000000000000001&duration=200&instance=1234567890ABCDEF1234567890ABCDEF&position=0&paused=0&buffering=1&local=1";
    current={identity_message,wcslen(identity_message),nullptr};
    assert(history::CurrentPlayback(&current));
    const auto client=history::client_playback.Read(double(GetTickCount64())/1000);
    assert(client.available&&client.instance=="1234567890abcdef1234567890abcdef"&&client.buffering==1);
    assert(client.boundary==blocked_boundary+3&&client.position==0);
    current={clear_message,wcslen(clear_message),nullptr};
    assert(history::CurrentPlayback(&current)&&history::client_playback.Token()==blocked_boundary+6);

    // Current quality is a fresh exact cached identity, not a historical setting.
    history::Media media; media.title=L"Song";media.artist=L"Artist";media.album=L"Album";media.duration=200;
    history::RichMetadata record;record.title="Song";record.artist="Artist";record.album="Album";
    record.uri="spotify:track:0000000000000000000001";record.duration=200;
    record.playback_quality="very_high";record.quality_time=GetTickCount64();
    history::cache.Put(record);
    assert(history::ReadClientPlaybackQuality(media)=="very_high");
    media.artist=L"Other";assert(history::ReadClientPlaybackQuality(media).empty());media.artist=L"Artist";
    record.quality_time=GetTickCount64()-30000;history::cache.Put(record);
    assert(history::ReadClientPlaybackQuality(media).empty());
    record.quality_time=GetTickCount64()+30000;history::cache.Put(record);
    assert(history::ReadClientPlaybackQuality(media).empty());
    record.quality_time=GetTickCount64();history::cache.Put(record);
    record.uri="spotify:track:0000000000000000000002";history::cache.Put(record);
    assert(history::ReadClientPlaybackQuality(media).empty());
    assert(MH_Initialize()==MH_OK);
    CefStorage<history::Client> storage;
    expected_client=&storage.api;
    storage.api.methods[4]=reinterpret_cast<void*>(OriginalDisplay);
    storage.api.methods[14]=reinterpret_cast<void*>(OriginalLoad);
    display.api.methods[6]=reinterpret_cast<void*>(OriginalConsole);
    load.api.methods[0]=reinterpret_cast<void*>(OriginalLoading);
    load.api.methods[2]=reinterpret_cast<void*>(OriginalEnd);
    browser.api.base.release=ReleaseBrowser;
    const auto original_client=storage.api;
    const auto original_display=display.api;
    const auto original_load=load.api;
    history::original_create=ReceiveBrowserClient;
    history::original_sync=ReceiveSyncClient;
    history::original_view=ReceiveViewClient;
    assert(history::CreateHook(nullptr,&storage.api,nullptr,nullptr,nullptr,nullptr)==1);
    assert(received_client==&storage.api&&"metadata interception replaced Spotify's CEF client identity");
    assert(history::SyncHook(nullptr,&storage.api,nullptr,nullptr,nullptr,nullptr)==&browser.api);
    assert(received_client==&storage.api);
    assert(history::ViewHook(&storage.api,nullptr,nullptr,nullptr,nullptr,nullptr)==&browser.api);
    assert(received_client==&storage.api);
    auto d=reinterpret_cast<history::Display*(*)(history::Client*)>(storage.api.methods[4])(&storage.api);
    auto l=reinterpret_cast<history::Load*(*)(history::Client*)>(storage.api.methods[14])(&storage.api);
    assert(d==&display.api&&l==&load.api);
    wchar_t ordinary[]=L"ordinary console message";history::String text{ordinary,wcslen(ordinary),nullptr};
    assert(reinterpret_cast<int(*)(history::Display*,history::Browser*,int,const history::String*,const history::String*,int)>(d->methods[6])(d,&browser.api,2,&text,nullptr,17)==9);
    reinterpret_cast<void(*)(history::Load*,history::Browser*,int,int,int)>(l->methods[0])(l,&browser.api,1,0,1);
    reinterpret_cast<void(*)(history::Load*,history::Browser*,history::Frame*,int)>(l->methods[2])(l,&browser.api,nullptr,200);
    assert(console_calls==1&&loading_calls==1&&end_calls==1&&browser_releases==3);
    assert(memcmp(&original_client,&storage.api,sizeof(original_client))==0);
    // Console interception patches its callback slot in place; every other
    // public field and the private CEF wrapper identity must remain intact.
    assert(display.api.methods[6]==reinterpret_cast<void*>(history::Console));
    assert(history::console_callback.Original<void*>()==original_display.methods[6]);
    auto expected_display=original_display;
    expected_display.methods[6]=reinterpret_cast<void*>(history::Console);
    assert(memcmp(&expected_display,&display.api,sizeof(expected_display))==0);
    assert(memcmp(&original_load,&load.api,sizeof(original_load))==0);
    assert(storage.type==0x434546434c49454eULL&&storage.object==&storage&&storage.wrapper==&storage);
    assert(display.type==0x434546434c49454eULL&&display.object==&display&&display.wrapper==&display);
    assert(load.type==0x434546434c49454eULL&&load.object==&load&&load.wrapper==&load);
    assert(history::ObserveClient(nullptr)==nullptr);
    assert(MH_Uninitialize()==MH_OK);
    std::puts("metadata client/handler identity and original callback ownership preserved");
}
