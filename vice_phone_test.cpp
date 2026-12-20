#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <iostream>
static SHORT quiet_keys(int){return 0;}
#define GetAsyncKeyState quiet_keys
#include "vice_phone.hpp"
#undef GetAsyncKeyState
using namespace vicephone;
static unsigned tile=73,event=73,owner=0,paints=0,labels=0;
static bool callActive=false,home=true;
static int slot=4;
static vise_status_t VISE_CALL screen(void*,vise_gameui_phone_state_v1* o){
    o->home_active=home;o->focused_slot=slot;o->overlay_token=owner;o->native_overlay_busy=owner!=0;return VISE_OK;
}
static vise_status_t VISE_CALL shows(void*,int32_t* o){*o=home;return VISE_OK;}
static vise_status_t VISE_CALL poll(void*,uint32_t id,uint32_t* out){assert(id==tile);*out=event;event=0;return VISE_OK;}
static vise_status_t VISE_CALL busy(void*,vise_gameui_phone_call_info_t* s){s->screen_registered=callActive;s->is_on_call=callActive;return VISE_OK;}
static vise_status_t VISE_CALL overlay(void*,uint32_t t,int32_t on,const char*){
    assert(t==Panel::token);if(on){assert(!owner);owner=t;}else if(owner==t)owner=0;return VISE_OK;
}
static vise_status_t VISE_CALL rect(void*,float*x,float*y,float*w,float*h){
    *x=.775f;*y=.445f;*w=.175f;*h=.485f;return VISE_OK;
}
static void VISE_CALL box(void*,float x,float y,float w,float h,float,float,float,float,float){
    assert(std::isfinite(x)&&std::isfinite(y)&&w>0&&h>0);++paints;
}
static void VISE_CALL line(void*,float,float,float,float,float,float,float,float,float){}
static void VISE_CALL label(void*,float x,float y,vise_str_view_t s,float,float,float,float,float,int32_t){
    assert(s.len>0 && s.len<260 && std::isfinite(x) && std::isfinite(y));++labels;
}
int main(){
    Panel p;
    assert(!p.bind(nullptr));
    p.tile=tile;p.api.ctx=&p;
    p.api.phone_is_open=shows;p.api.phone_screen_state=screen;p.api.phone_app_poll=poll;
    p.api.phone_call_state=busy;p.api.phone_overlay_set=overlay;p.api.phone_screen_rect=rect;
    const unsigned a=XINPUT_GAMEPAD_A,x=XINPUT_GAMEPAD_X,b=XINPUT_GAMEPAD_B;
    const unsigned lb=XINPUT_GAMEPAD_LEFT_SHOULDER,rb=XINPUT_GAMEPAD_RIGHT_SHOULDER;
    assert(p.poll(true,a,1000)==Action::open && owner==Panel::token);
    assert(p.poll(true,a,1420)==Action::none);
    assert(p.poll(true,0,1440)==Action::none);
    assert(p.poll(true,a,1660)==Action::play);
    assert(p.poll(true,a,2160)==Action::none);
    p.poll(true,0,2200);
    assert(p.poll(true,rb,2500)==Action::next);
    assert(p.poll(true,rb,3300)==Action::none);
    p.poll(true,0,3340);
    assert(p.poll(true,lb,3700)==Action::previous);
    assert(p.poll(true,x,4050)==Action::change);
    assert(p.poll(true,x,4200)==Action::none);
    vise_draw_api_v1 d{}; d.size=sizeof d;d.draw_rect=box;d.draw_text=label;d.draw_line=line;
    for(float scale:{1.f,1.3333f,2.f}){
        d.viewport_width=1920*scale;d.viewport_height=1080*scale;
        View v{};v.title=std::string(450,'z');v.artist="Long test title";v.progress=.75f;v.xbox=scale!=2;
        p.present(v,GetTickCount64());Panel::render(&p,&d);
    }
    assert(paints>45 && labels>=21);
    assert(p.poll(true,b,4300)==Action::close && !owner);
    unsigned n=paints;Panel::render(&p,&d);assert(n==paints);
    owner=87;event=tile;assert(p.poll(true,a,4500)==Action::none && owner==87);
    owner=0;event=tile;assert(p.poll(true,a,4650)==Action::open);
    callActive=true;p.poll(true,0,4900);assert(!p.opened&&!owner);
    callActive=false;event=tile;p.poll(true,a,5100);slot++;p.poll(true,0,5400);assert(!p.opened&&!owner);
    event=tile;p.poll(true,a,5600);home=false;p.poll(true,0,6050);assert(!p.opened&&!owner);
    home=true;event=tile;p.poll(true,a,6200);p.poll(false,0,6400);assert(!p.opened&&!owner);
    std::cout<<"PASS tile events, controls, focus loss, calls, owner isolation, close and three mock display sizes\n";
}
