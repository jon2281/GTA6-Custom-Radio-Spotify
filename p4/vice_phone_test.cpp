#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <iostream>
static int key_down=0;
static SHORT quiet_keys(int k){return k==key_down?SHORT(0x8000):0;}
#define GetAsyncKeyState quiet_keys
#include "vice_phone.hpp"
#undef GetAsyncKeyState
using namespace vicephone;
static unsigned tile=73,event=73,owner=0;
static bool callActive=false,home=true,ours=true,locked=false,filling=false;
static unsigned generation=0,clearGen=0,kind=0,focusId=0;
static int slot=4;
static vise_status_t VISE_CALL chosen(void*,vise_gameui_phone_app_v1* o){
    o->custom=1;o->locked=locked;o->id=ours?tile:tile+2;o->slot=slot;return VISE_OK;
}
static int gridSlot=4;
static bool gridEnabled=true,inputs=true;
static unsigned gridId=tile,gridCalls=0;
static vise_status_t VISE_CALL grid(void*,vise_gameui_phone_grid_v1* g){
    ++gridCalls;assert(g->size==sizeof(*g));
    g->inputs_enabled=inputs;g->focused_index=gridSlot;g->count=9;
    g->tiles[4].enabled=gridEnabled;g->tiles[4].app_id=gridId;
    return VISE_OK;
}
static vise_status_t VISE_CALL missing(void*,vise_gameui_phone_app_v1*){return VISE_ERR_NOT_FOUND;}
static vise_status_t VISE_CALL screen(void*,vise_gameui_phone_state_v1* o){
    o->home_clear_generation=clearGen;o->home_fill_active=filling;
    o->focused_app_kind=kind;o->focused_tile_id=o->focused_app_id=focusId;
    o->home_fill_generation=generation;o->home_active=home;o->focused_slot=slot;o->overlay_token=owner;o->native_overlay_busy=owner!=0;return VISE_OK;
}
static vise_status_t VISE_CALL shows(void*,int32_t* o){*o=home;return VISE_OK;}
static vise_status_t VISE_CALL poll(void*,uint32_t id,uint32_t* out){assert(id==tile);*out=event;event=0;return VISE_OK;}
static vise_status_t VISE_CALL busy(void*,vise_gameui_phone_call_info_t* s){s->screen_registered=callActive;s->is_on_call=callActive;return VISE_OK;}
static vise_status_t VISE_CALL overlay(void*,uint32_t t,int32_t on,const char*){
    assert(t==Panel::token);if(on){assert(!owner);owner=t;}else if(owner==t)owner=0;return VISE_OK;
}
static void p4checks(){
    Keys k;
    constexpr auto down=XINPUT_GAMEPAD_DPAD_DOWN,up=XINPUT_GAMEPAD_DPAD_UP;
    assert(k.read(down,1000)==Action::none);
    assert(k.read(0,1210)==Action::none);
    assert(k.read(down,1420)==Action::theme);
    assert(k.read(down,1680)==Action::none);
    assert(k.read(0,1820)==Action::none);
    assert(k.read(down|XINPUT_GAMEPAD_RIGHT_SHOULDER,2120)==Action::none);
    assert(k.read(0,2300)==Action::none);
    assert(k.read(up,2600)==Action::options);
    Navigator nav;
    auto send=[&](Action a){return nav.route(a,false);};
    assert(send(Action::theme)==Action::theme && !nav.menu);
    assert(send(Action::options)==Action::none && nav.menu && nav.row==Row::transport);
    assert(send(Action::play)==Action::play);
    for(auto target:{Action::previous,Action::next,Action::shuffle,Action::repeat,Action::theme}){
        assert(send(Action::theme)==Action::none);
        assert(send(Action::play)==target);
    }
    send(Action::theme);assert(nav.row==Row::saved);
    assert(send(Action::play)==Action::none && nav.library);
    auto list=[&](Action a){return nav.route(a,false,8);};
    assert(list(Action::theme)==Action::none && nav.index==1);
    assert(list(Action::chooseMix)==Action::none && nav.mix==2);
    assert(list(Action::change)==Action::addMix);
    assert(list(Action::play)==Action::replay);
    assert(list(Action::next)==Action::none && nav.playlist==1 && nav.index==0);
    assert(list(Action::change)==Action::none);
    assert(list(Action::heart)==Action::none && nav.confirmRemove);
    assert(list(Action::close)==Action::none && !nav.confirmRemove && nav.library);
    list(Action::heart);assert(list(Action::play)==Action::eraseSaved);
    list(Action::search);list(Action::options);list(Action::heart);list(Action::play);
    assert(nav.searching && nav.query=="5");
    list(Action::change);assert(nav.query.empty());
    list(Action::close);assert(!nav.searching);
    list(Action::search);list(Action::play);list(Action::search);assert(nav.query=="A" && !nav.searching);
    Matches filter;
    std::vector<Favorite> songs={{false,"The rain","Blue"},{true,"Gold","Artist 17"},{false,"Night","Cloud"}};
    filter.update(nav,songs,1);assert(filter.ids.size()==2);
    nav.query="ARTIST17";filter.update(nav,songs,1);assert(filter.ids.size()==1 && filter.ids[0]==1);
    nav.query="NOTHING";filter.update(nav,songs,1);assert(filter.ids.empty());
    list(Action::close);assert(nav.library && nav.query.empty());
    list(Action::close);assert(!nav.library && nav.menu);
    send(Action::theme);assert(nav.row==Row::exportPage && send(Action::play)==Action::exportList);
    assert(send(Action::theme)==Action::none && nav.row==Row::spotify);
    assert(send(Action::options)==Action::none && nav.row==Row::exportPage);
    send(Action::theme);send(Action::theme);
    assert(nav.row==Row::youtube && send(Action::play)==Action::change);
    assert(nav.route(Action::play,true)==Action::none && !nav.menu);
    send(Action::options);
    assert(send(Action::close)==Action::none && !nav.menu);
    assert(send(Action::close)==Action::close);
    wchar_t cwd[MAX_PATH]{};
    const auto len=GetCurrentDirectoryW(MAX_PATH,cwd);
    assert(len && len<MAX_PATH);
    std::wstring dir=std::wstring(cwd)+L"\\theme-test-"+std::to_wstring(GetCurrentProcessId());
    assert(CreateDirectoryW(dir.c_str(),nullptr));
    Theme day,dusk,again;
    day.load(dir);assert(!day.sunset && day.toggle());
    dusk.load(dir);assert(dusk.sunset && dusk.toggle());
    again.load(dir);assert(!again.sunset);
    assert(DeleteFileW(again.path.c_str()));
    assert(RemoveDirectoryW(dir.c_str()));
    std::cout<<"PASS P4 theme saved both ways, button holds, navigation, nested Back and service selection\n";
}
int main(){
    p4checks();
    Panel p;
    assert(!p.bind(nullptr));
    p.tile=tile;p.api.ctx=&p;
    p.api.phone_is_open=shows;p.api.phone_screen_state=screen;p.api.phone_app_poll=poll;
    p.api.phone_call_state=busy;p.api.phone_overlay_set=overlay;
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
    View v{};v.title=std::string(450,'z');v.artist="Long test title";v.progress=.75f;
    p.present(v,GetTickCount64());assert(p.view.title.size()==450 && p.updated.load());
    assert(p.poll(true,b,4300)==Action::close && !owner);
    assert(!p.updated.load());
    owner=87;event=tile;assert(p.poll(true,a,4500)==Action::none && owner==87);
    owner=0;event=tile;assert(p.poll(true,a,4650)==Action::open);
    callActive=true;p.poll(true,0,4900);assert(!p.opened&&!owner);
    callActive=false;event=tile;p.poll(true,a,5100);slot++;p.poll(true,0,5400);assert(!p.opened&&!owner);
    event=tile;p.poll(true,a,5600);home=false;p.poll(true,0,6050);assert(!p.opened&&!owner);
    home=true;event=tile;p.poll(true,a,6200);p.poll(false,0,6400);assert(!p.opened&&!owner);
    assert(!fresh(0,0) && !fresh(1000<<2,3120) && fresh(1000<<2,1310));
    assert(ready(1,true) && !ready(1,false) && ready(2,false) && !ready(2,true));
    p.api.phone_selected_app=chosen;
    event=0;ours=false;
    p.poll(true,0,6600);assert(p.poll(true,a,6800)==Action::none && !owner);
    ours=true;assert(p.poll(true,a,7100)==Action::none && !owner);
    p.poll(true,0,7160);assert(p.poll(true,a,7300)==Action::open && p.fallback);
    assert(p.poll(true,0,7500,false)==Action::none && p.opened && !p.updated.load());
    assert(p.poll(true,a,7800,true)==Action::none && p.opened);
    assert(p.poll(true,0,8000)==Action::none && p.opened);
    View pic{};pic.cover=std::make_shared<fm::CoverImage>();pic.duration=123;pic.elapsed=48;
    p.present(pic,GetTickCount64());assert(p.view.cover && p.view.duration==123);
    p.poll(true,b,8240);assert(!p.opened && !owner);
    event=tile;p.poll(true,0,8700,false);assert(!p.opened && p.pending_until);
    assert(p.poll(true,0,8920)==Action::open);
    p.poll(true,0,9100,false);p.poll(true,0,12200,false);assert(owner && p.opened && !p.updated.load());
    assert(p.poll(true,a,12300)==Action::none && p.opened && !p.paused_since);
    assert(p.poll(true,a,12350)==Action::none);
    p.poll(true,0,12380);home=false;p.poll(true,0,12400);assert(!p.opened&&!owner);home=true;
    event=tile;p.poll(true,0,12500,false);++generation;
    assert(p.poll(true,0,12700)==Action::none && !p.opened);
    event=tile;p.poll(true,0,12800,false);
    assert(p.poll(true,0,14400)==Action::none && !owner);
    event=tile;p.poll(true,0,14900);owner=86;p.poll(true,0,15100);assert(owner==86 && !p.opened);
    owner=0;slot=-1;p.api.phone_grid_snapshot=grid;p.api.phone_selected_app=missing;
    // No focus event on a fresh home. A held modifier cannot block controller A.
    key_down=VK_SHIFT;p.poll(false,0,15200);
    assert(p.poll(true,0,15300)==Action::none && !gridCalls);
    assert(p.poll(true,a,15400)==Action::open && p.fallback && p.slot==4 && gridCalls==1);
    key_down=0;p.poll(true,0,15700);
    assert(p.poll(true,b,15800)==Action::close && !owner);
    p.poll(true,0,15830);key_down=VK_RETURN;
    assert(p.poll(true,0,15900)==Action::open && p.fallback);
    key_down=0;p.poll(true,0,16200);p.poll(true,0,16500,false);
    gridId=tile+1;assert(p.poll(true,0,26500)==Action::close && !owner);
    assert(p.poll(true,a,26700)==Action::none && !owner);
    p.poll(true,0,26750);gridId=tile;inputs=false;
    assert(p.poll(true,a,26800)==Action::none && !owner);
    p.poll(true,0,26850);inputs=true;gridEnabled=false;
    assert(p.poll(true,a,26900)==Action::none && !owner);
    p.poll(true,0,26950);gridEnabled=true;gridSlot=9;
    assert(p.poll(true,a,27000)==Action::none && !owner);
    p.poll(true,0,27050);gridSlot=-1;
    assert(p.poll(true,a,27100)==Action::none && !owner);
    p.poll(true,0,27150);gridSlot=4;kind=VISE_GAMEUI_PHONE_FOCUS_STOCK_APP;
    event=tile;assert(p.poll(true,a,27200)==Action::none && !owner);
    p.poll(true,0,27250);kind=VISE_GAMEUI_PHONE_FOCUS_NONE;focusId=tile+1;
    assert(p.poll(true,a,27300)==Action::none && !owner);
    p.poll(true,0,27350);focusId=0;p.api.phone_selected_app=chosen;locked=true;
    assert(p.poll(true,a,27400)==Action::none && !owner);
    p.poll(true,0,27450);locked=false;ours=false;
    assert(p.poll(true,a,27500)==Action::none && !owner);
    // Retain the origin of a one-shot launch until its own fill completes.
    p.api.phone_selected_app=missing;gridSlot=-1;filling=true;++clearGen;event=tile;
    assert(p.poll(true,0,27600)==Action::none && p.pending_until && !p.fallback);
    assert(p.poll(true,0,27700)==Action::none && p.pending_until && !event);
    filling=false;++generation;
    assert(p.poll(true,0,27800)==Action::open && !p.fallback && !p.pending_until);
    p.poll(true,0,28100,false);++clearGen;filling=true;
    p.poll(true,0,28200,false);assert(!owner&&!p.opened);
    event=tile;p.poll(true,0,28300);++clearGen;
    assert(p.poll(true,0,28400)==Action::none && !p.pending_until && !owner);
    event=tile;p.poll(true,0,28500);callActive=true;
    assert(p.poll(true,0,28600)==Action::none && !p.pending_until && !owner);
    callActive=false;event=tile;p.poll(true,0,28700);
    assert(p.poll(true,b,28800)==Action::none && !p.pending_until && !owner);
    event=tile;p.poll(true,0,28900);filling=false;++generation;kind=VISE_GAMEUI_PHONE_FOCUS_STOCK_APP;
    assert(p.poll(true,0,29000)==Action::none && !p.pending_until && !owner);
    std::cout<<"PASS fresh grid, held modifier, rapid reopen, deferred launch, active fill, stock app protection\n";
    std::cout<<"PASS focus recovery, selected icon, stale launch, track art, display data and session gates\n";
    std::cout<<"PASS tile events, controls, focus loss, calls, owner isolation, close and content\n";
}
