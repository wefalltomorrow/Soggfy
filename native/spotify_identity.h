#pragma once
#include <string>
namespace history {
inline bool ValidSpotifyUri(const std::string& uri,const char* kind) {
    const std::string prefix=std::string("spotify:")+kind+":";
    if(uri.size()!=prefix.size()+22||uri.compare(0,prefix.size(),prefix)!=0)return false;
    for(size_t i=prefix.size();i<uri.size();++i) {
        const char c=uri[i];
        if(!((c>='0'&&c<='9')||(c>='A'&&c<='Z')||(c>='a'&&c<='z')))return false;
    }
    return true;
}
inline bool LooksLikeSpotifyOpenUrl(const std::string& value) {
    const std::string https="https://open.spotify.com";
    const std::string http="http://open.spotify.com";
    auto matchesHost=[&](const std::string& prefix) {
        return value.compare(0,prefix.size(),prefix)==0&&
            (value.size()==prefix.size()||value[prefix.size()]=='/'||value[prefix.size()]=='?'||value[prefix.size()]=='#');
    };
    return matchesHost(https)||matchesHost(http);
}
inline bool CanonicalSpotifyUrlToUri(const std::string& url,std::string& uri) {
    const std::string prefix="https://open.spotify.com/";
    if(url.compare(0,prefix.size(),prefix)!=0)return false;
    const size_t kindEnd=url.find('/',prefix.size());
    if(kindEnd==std::string::npos)return false;
    const std::string kind=url.substr(prefix.size(),kindEnd-prefix.size());
    if(kind!="track"&&kind!="episode")return false;
    const size_t idStart=kindEnd+1;
    if(url.size()<idStart+22)return false;
    for(size_t i=idStart;i<idStart+22;++i) {
        const char c=url[i];
        if(!((c>='0'&&c<='9')||(c>='A'&&c<='Z')||(c>='a'&&c<='z')))return false;
    }
    const size_t rest=idStart+22;
    if(rest<url.size()) {
        if(url[rest]!='?'||rest+1==url.size())return false;
        for(size_t i=rest+1;i<url.size();++i) {
            const unsigned char c=static_cast<unsigned char>(url[i]);
            if(c=='%') {
                if(i+2>=url.size())return false;
                for(size_t j=i+1;j<=i+2;++j) {
                    const char h=url[j];
                    if(!((h>='0'&&h<='9')||(h>='A'&&h<='F')||(h>='a'&&h<='f')))return false;
                }
                i+=2;
            } else if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||
                c=='-'||c=='.'||c=='_'||c=='~'||c=='!'||c=='$'||c=='&'||c=='\''||c=='('||c==')'||
                c=='*'||c=='+'||c==','||c==';'||c=='='||c==':'||c=='@'||c=='/'||c=='?'))return false;
        }
    }
    uri="spotify:"+kind+":"+url.substr(idStart,22);
    return true;
}
}
