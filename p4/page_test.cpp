#define NOMINMAX
#include "vice_playlist_page.hpp"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <fstream>
using namespace vicephone;
int main(){
    auto dir=std::filesystem::current_path()/(L"qa-音楽-"+std::to_wstring(GetTickCount64()));
    assert(std::filesystem::create_directory(dir));
    auto f=dir/"Vice Air Playlists.html";
    auto read=[&](){std::ifstream in(f,std::ios::binary);return std::string(std::istreambuf_iterator<char>(in),{});};
    std::array<Favorites,4> lists;
    for(unsigned i=0;i<4;++i)assert(lists[i].load(dir.wstring(),i));
    assert(export_page(dir.wstring(),lists));
    auto empty=read();
    for(auto x:{"Saved on PC","Mix 1","Mix 2","Mix 3","Save a track","script-src 'none'","default-src 'none'","connect-src 'none'","content=\"off\""})assert(empty.find(x)!=std::string::npos);
    assert(empty.find("https://")==std::string::npos);
    assert(lists[0].toggle({false,"<script>alert('x')</script>","&\"/Ω"}));
    assert(lists[2].toggle({true,"雪 ✨","Vice / ?#%"}));
    assert(export_page(dir.wstring(),lists));
    auto page=read();
    for(auto x:{"href=\"https://open.spotify.com/search/%3Cscript%3Ealert%28%27x%27%29%3C%2Fscript%3E%20%26%22%2F%CE%A9\"","href=\"https://music.youtube.com/search?q=%E9%9B%AA%20%E2%9C%A8%20Vice%20%2F%20%3F%23%25\"","&lt;script&gt;alert(&#39;x&#39;)","&amp;&quot;/Ω","雪 ✨"})assert(page.find(x)!=std::string::npos);
    for(auto x:{"<script","<img","src=\"","<iframe","onload=","javascript:","url("})assert(page.find(x)==std::string::npos);
    for(auto s:{std::string("PRIVATE"),page.substr(0,page.size()-10),std::string("customized ")+page}){
        std::ofstream(f,std::ios::binary|std::ios::trunc)<<s;
        assert(!export_page(dir.wstring(),lists) && read()==s);
    }
    assert(!playlist_page::store(f.wstring(),std::string(playlist_page::limit+1,'a')));
    for(auto file:{"Vice Air Playlists.html","vice-air-favorites.tsv","vice-air-mix-2.tsv"})assert(std::filesystem::remove(dir/file));
    assert(std::filesystem::remove(dir));
    std::cout<<"PASS 4 sections, no remote resources, escaped UTF-8 data, isolated click searches, generated replacement and foreign, partial or oversized file protection\n";
}
