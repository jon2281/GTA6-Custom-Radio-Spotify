#define NOMINMAX
#include "vice_handset_art.hpp"
#include <cassert>
#include <chrono>
#include <fstream>
#include <iostream>
#include <limits>

namespace {
constexpr int W=690,H=1206;
void save(const char* name,std::vector<uint8_t> out){
    BITMAPFILEHEADER head{};
    BITMAPINFOHEADER info{};
    head.bfType=0x4d42;head.bfOffBits=sizeof(head)+sizeof(info);
    head.bfSize=head.bfOffBits+DWORD(out.size());
    info.biSize=sizeof(info);info.biWidth=W;info.biHeight=-H;
    info.biPlanes=1;info.biBitCount=32;info.biCompression=BI_RGB;
    for(size_t i=0;i<out.size();i+=4)std::swap(out[i],out[i+2]);
    std::ofstream file(name,std::ios::binary);
    file.write((const char*)&head,sizeof head);
    file.write((const char*)&info,sizeof info);
    file.write((const char*)out.data(),out.size());
    assert(file.good());
}
unsigned color(const std::vector<uint8_t>& out,int x,int y){
    const auto p=out.data()+(y*W+x)*4;
    return (p[0]<<16)|(p[1]<<8)|p[2];
}
void exercise(){
    using namespace vicephone;
    HandsetArt art;
    View v;
    v.title="After Hours on the Causeway";v.artist="Ocean Drive Ensemble";
    v.mode="IN CAR  /  PLAYING";v.playing=true;v.duration=276;v.elapsed=97;v.progress=97.f/276;
    std::vector<uint8_t> out;
    const auto render=[&]{
        assert(art.raster(v,out));assert(out.size()==size_t(W)*H*4);
        if(!v.sunset)assert(color(out,0,0)==0xf8f5ef);
        else assert(color(out,0,0)!=0xf8f5ef && (v.menu || color(out,345,906)==0x51f6e3));
        for(size_t i=3;i<out.size();i+=4)if(out[i]!=255){
            std::cerr<<"alpha at "<<(i/4)%W<<" "<<(i/4)/W<<" = "<<int(out[i])<<"\n";
            assert(out[i]==255);
        }
    };
    render();
    assert(color(out,70,54)==0x255ec8);
    save("handset-xbox.bmp",out);
    const auto day=out;
    v.sunset=true;
    render();
    save("handset-sunset.bmp",out);
    const auto dusk=out;
    v.menu=true;v.players=3;v.shuffle=-1;v.libraryReady=true;v.total=5;
    render();assert(out!=dusk);
    save("handset-menu.bmp",out);const auto menuFrame=out;
    v.shuffle=0;render();assert(out!=menuFrame);
    auto off=out;v.shuffle=1;render();assert(out!=off);
    v.shuffle=-1;
    for(int j=0;j<int(Row::count);++j){
        v.row=Row(j);render();
        assert(color(out,55,293+74*j)==0x51f6e3);
        assert((color(out,55,293+74*int(Row::transport))==0x51f6e3)==(v.row==Row::transport));
    }
    v.libraryReady=true;v.library=true;v.total=5;v.index=0;v.canReplay=true;
    v.saved[0]={false,"After Hours on the Causeway","Ocean Drive Ensemble"};
    v.saved[1]={true,"Parking Ticket Paradise","Sol Mar"};
    v.saved[2]={false,"Alligator Crossing","Motion Park"};
    v.saved[3]={true,"Lost on the Loop","Pier 7"};
    v.saved[4]={false,"Left Lane Lullaby","Beachfront Club"};
    render();save("handset-saved.bmp",out);
    auto libraryFrame=out;
    v.confirmRemove=true;render();assert(out!=libraryFrame);
    v.confirmRemove=false;v.searching=true;v.query="OC";v.total=1;v.cursor=2;
    render();save("handset-search.bmp",out);assert(out!=libraryFrame);
    v.searching=false;v.total=0;render();assert(out!=libraryFrame);
    v.library=false;v.total=5;
    v.sunset=false;v.row=Row::youtube;v.xbox=false;
    render();save("handset-menu-white.bmp",out);
    v={};v.title="After Hours on the Causeway";v.artist="Ocean Drive Ensemble";
    v.mode="IN CAR  /  PLAYING";v.playing=true;v.duration=276;v.elapsed=97;v.progress=97.f/276;v.sunset=true;
    render();assert(out==dusk);
    std::cout<<"PASS now playing, player controls, all selected rows and three shuffle states\n";
    v.liked=v.liking=true;
    render();assert(out==dusk); // inactive players should not get heart prompts
    v.likeAvailable=true;v.liked=v.liking=false;
    render();
    assert(color(out,413,1093)!=0xff6098);
    save("handset-like.bmp",out);
    v.liked=true;
    render();save("handset-local.bmp",out);
    v.xbox=false;
    render();assert(color(out,413,1093)==0xff6098);
    save("handset-liked.bmp",out);
    v.liking=true;
    render();assert(color(out,402,1093)==0xff6098);
    v.xbox=true;
    v.sunset=false;
    render();assert(color(out,413,1093)==0xc42159);
    save("handset-saving.bmp",out);
    v.likeAvailable=v.liking=v.liked=false;
    render();assert(out==day);
    auto artBytes=std::make_shared<fm::CoverImage>();
    artBytes->w=512;artBytes->h=256;artBytes->rgba.resize(512*256*4);
    for(int i=0;i<512*256;++i){
        auto p=artBytes->rgba.data()+i*4;p[0]=235;p[1]=70;p[2]=22;p[3]=i<512*128?255:128;
    }
    v.cover=artBytes;v.xbox=false;v.youtube=true;v.playing=false;v.progress=1;
    v.title="Dímelo otra vez \xf0\x9f\x8c\xb4 — 照らす朝 " + std::string(200,'W');
    v.artist=std::string(4000,'Z');
    v.note="Open YouTube Music - Radio";
    render();
    assert(color(out,345,145)==0x21242e && color(out,345,580)==0x21242e);
    assert(color(out,345,290)==0xeb4616);
    assert(color(out,345,400)!=0xeb4616 && color(out,345,400)!=0x21242e);
    save("handset-ps.bmp",out);
    v.sunset=true;
    const auto start=std::chrono::steady_clock::now();
    for(int i=0;i<24;++i){++v.elapsed;assert(art.raster(v,out));}
    const auto end=std::chrono::steady_clock::now();
    std::cout<<"Average frame with cached cover "<<std::chrono::duration<double,std::milli>(end-start).count()/24<<" ms\n";
    v={};artBytes.reset();
    auto bad=std::make_shared<fm::CoverImage>();bad->w=999;bad->h=999;v.cover=bad;
    v.progress=std::numeric_limits<float>::quiet_NaN();
    v.elapsed=std::numeric_limits<double>::infinity();v.artist="\xff\xf0\x86";
    render();assert(color(out,345,290)!=0xeb4616);
    std::cout<<"PASS raster size, opacity, channel order, artwork aspect and alpha, UTF-8, fallback, both controller layouts\n";
    std::cout<<"PASS reversible day/sunset, unavailable, hollow, filled and pending heart states\n";
}
}
int main(){std::thread worker(exercise);worker.join();}
