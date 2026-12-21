#define NOMINMAX
#include "vice_favorites.hpp"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <fstream>
using namespace vicephone;
int main(){
    auto dir=std::filesystem::current_path()/(L"test-音楽-"+std::to_wstring(GetTickCount64()));
    assert(std::filesystem::create_directory(dir));
    auto f=dir/"vice-air-favorites.tsv";
    auto bytes=[&](){std::ifstream in(f,std::ios::binary);return std::string(std::istreambuf_iterator<char>(in),{});};
    Favorite a{false,"Luz 🎶\t\n\\t Yo","@名\rBella"},b{true,a.title,a.artist},c{false,"=Y",""};
    Favorites one,two;
    assert(!one.toggle(a) && one.load(dir.wstring()) && !std::filesystem::exists(f));
    assert(two.load(dir.wstring()) && one.toggle(a) && one.has(a) && !one.has(b));
    assert(!two.toggle(b) && !two.has(b));
    assert(one.toggle(b) && one.toggle(c) && one.list().front().title=="=Y");
    assert(!one.toggle({true," ","x"}) && !one.toggle({true,"\xff","x"}));
    Favorites fresh;assert(fresh.load(dir.wstring()) && fresh.has(a) && fresh.has(b) && fresh.has(c));
    assert(fresh.toggle(a) && !fresh.has(a) && fresh.has(b) && fresh.toggle(c));
    auto before=bytes();assert(!one.toggle(b) && before==bytes() && one.has(b));
    Favorites now;assert(now.load(dir.wstring()) && now.toggle(b) && now.list().empty());
    assert(bytes()=="source\ttitle\tartist\n");
    Favorites mixes[3],invalidSlot;
    const Favorite songs[]={a,b,c};
    assert(!invalidSlot.load(dir.wstring(),4) && !invalidSlot.load(dir.wstring(),~0u) && !invalidSlot.toggle(a));
    for(unsigned i=0;i<3;++i){
        assert(mixes[i].load(dir.wstring(),i+1) && mixes[i].list().empty());
        assert(!mixes[i].load(dir.wstring(),0) && mixes[i].toggle(songs[i]));
        assert(std::filesystem::exists(dir/("vice-air-mix-"+std::to_string(i+1)+".tsv")));
    }
    assert(mixes[1].toggle(a) && mixes[1].list().front().title==a.title && mixes[1].toggle(b));
    assert(mixes[0].toggle(a));
    Favorites reopened[3],favorites;
    for(unsigned i=0;i<3;++i)assert(reopened[i].load(dir.wstring(),i+1));
    assert(reopened[0].list().empty() && reopened[1].list().size()==1 && reopened[1].has(a));
    assert(reopened[2].list().size()==1 && reopened[2].has(c));
    assert(favorites.load(dir.wstring(),0) && favorites.list().empty() && bytes()=="source\ttitle\tartist\n");
    for(unsigned i=1;i<=3;++i)assert(std::filesystem::remove(dir/("vice-air-mix-"+std::to_string(i)+".tsv")));
    std::cout<<"PASS three independent playlists, favorites isolation, reload, shared songs and invalid slot rejection\n";
    for(auto s:{"","abc","source\ttitle\tartist\nSpotify\twrong\\q\tv\n","source\ttitle\tartist\nSpotify\tcut\tline","source\ttitle\tartist\nSpotify\t\xff\ty\n","source\ttitle\tartist\nSpotify\tA\tX\nSpotify\tA\tX\n"}){
        std::ofstream(f,std::ios::binary|std::ios::trunc)<<s;
        Favorites invalid;assert(!invalid.load(dir.wstring()) && !invalid.toggle(a) && !now.toggle(a) && bytes()==s);
    }
    std::filesystem::remove(f);assert(std::filesystem::remove(dir));
    std::cout<<"PASS local favorites UTF-8, controls, escaped delimiters, separate sources, order, toggle, stale writes, invalid file, duplicate, incomplete and empty file safeguards\n";
}
