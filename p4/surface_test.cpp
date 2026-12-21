// Offline state-machine tests. No game, graphics device or live native calls.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <optional>
#include <tuple>
#include <type_traits>
#include "vice_surface.hpp"

namespace {
namespace n = vise::natives;
using Handle = vise::NativeHandle;
constexpr Handle ped{1,2}, phone{3,4}, other{3,5};
constexpr uint32_t model = 730, texture = 0x98765432u;
constexpr uint64_t picture = 0x12345678ABCDEF01ull;
constexpr int original = 15, mine = 26, competing = 32;

struct Mock {
    // Right hand holds an unrelated object. Low halves of both handles match.
    Handle right = other, left = phone;
    std::optional<bool> exists = true;
    bool drawFails = false, deferRestore = false, deferAttach = false;
    mutable bool failResetOnce = false;
    mutable int target = 0, screen = original;
    mutable unsigned allocs = 0, draws = 0, binds = 0, restores = 0, frees = 0;

    template<typename R, typename... Args>
    std::optional<R> try_call(uint64_t hash, Args... args) const {
        const auto a = std::tuple{args...};
        if constexpr (sizeof...(args) == 0) {
            assert(hash == n::HUD::GET_DEFAULT_SCRIPT_RENDERTARGET_RENDER_ID);
            return 0;
        } else if constexpr (std::is_same_v<R,Handle>) {
            assert(std::get<0>(a) == ped);
            if (hash == n::ENTITY::_GET_ENTITY_ATTACHED_TO_PED_RIGHT_HAND) return right;
            assert(hash == n::ENTITY::_GET_ENTITY_ATTACHED_TO_PED_LEFT_HAND);
            return left;
        } else if constexpr (std::is_same_v<R,bool>) {
            assert(hash == n::ENTITY::DOES_ENTITY_EXIST && std::get<0>(a) == phone);
            return exists;
        } else if constexpr (sizeof...(args) == 1) {
            const auto h = std::get<0>(a);
            if (hash == n::MOBILE::_GET_MOBILE_PHONE_MODEL_FOR_PED) {
                assert(h == ped);
                return model;
            }
            assert(hash == n::ENTITY::GET_ENTITY_MODEL && (h == phone || h == other));
            return h == phone ? model : model + 1;
        } else if constexpr (sizeof...(args) == 4) {
            assert(hash == n::GRAPHICS::_ALLOCATE_RENDER_TARGET);
            assert((a == std::tuple{690,1206,28,false}));
            assert(allocs == frees);
            ++allocs;
            return mine;
        } else {
            assert(std::get<0>(a) == phone && std::get<1>(a) == 0);
            if constexpr (sizeof...(args) == 2) {
                assert(hash == n::HUD::_GET_ENTITY_RENDER_TARGET_ID);
                return screen;
            } else {
                assert(hash == n::GRAPHICS::_UPDATE_RENDER_TARGET_ON_ENTITY);
                assert(target == 0 && screen != competing);
                const auto id = std::get<2>(a);
                if (id == mine) {
                    assert(draws >= 3 && screen == original);
                    ++binds;
                    if (!deferAttach) screen = mine;
                } else {
                    assert(id == original);
                    ++restores;
                    if (!deferRestore) screen = original;
                }
                return 1;
            }
        }
    }

    template<typename... Args>
    bool invoke_void(uint64_t hash, Args... args) const {
        const auto a = std::tuple{args...};
        if constexpr (sizeof...(args) == 1) {
            const int id = std::get<0>(a);
            if (hash == n::HUD::SET_TEXT_RENDER_ID) {
                assert((target == 0 && id == mine) || (target == mine && id == 0));
                if (id == 0 && failResetOnce) {
                    failResetOnce = false;
                    return false;
                }
                target = id;
            } else {
                assert(hash == n::GRAPHICS::_DEALLOCATE_RENDER_TARGET);
                assert(id == mine && target == 0 && screen != mine && frees < allocs);
                ++frees;
            }
            return true;
        } else {
            assert(hash == n::GRAPHICS::_DRAW_SCRIPT_SPRITE_WITH_UV && target == mine);
            assert((a == std::tuple{picture,texture,.5f,.5f,1.f,1.f,0.f,
                                    255,255,255,255,0.f,0.f,1.f,1.f}));
            ++draws;
            return !drawFails;
        }
    }
};

struct Run {
    Mock inv;
    vicephone::Surface surface;
    bool tick(uint64_t now, bool active = true) {
        const bool ok = surface.step(inv,ped,active,now,picture,texture);
        assert(inv.target == 0);
        return ok;
    }
    void warm(uint64_t start = 1000) {
        const auto before = inv.draws;
        for (int i = 0; i < 3; ++i) {
            assert(tick(start + 16*i));
            assert(inv.draws == before + i + 1 && surface.id == mine);
            assert(surface.attached == (i == 2) && !surface.confirmed);
        }
    }
    void open() {
        warm();
        assert(tick(1048) && surface.confirmed && inv.screen == mine && inv.binds == 1);
    }
};

void deferred_display() {
    Run r;
    r.inv.deferAttach=true;
    r.warm();
    for(int t=1050;t<12500;t+=34)
        assert(r.tick(t) && r.surface.attached && !r.surface.confirmed);
    assert(r.inv.binds==1 && r.inv.screen==original);
    assert(r.tick(12500,false) && r.inv.restores==1);
    assert(r.tick(12530,false) && r.tick(13030,false) && r.inv.frees==1);
    r.inv.deferAttach=false;
    r.warm(13100);
    assert(r.tick(13150) && r.surface.confirmed);
}

void restore_and_reopen() {
    Run r;
    r.open();
    r.inv.deferRestore = true;
    assert(r.tick(1100,false) && r.inv.restores == 1 && r.inv.screen == mine);
    assert(r.tick(1900,false) && !r.inv.frees);
    r.inv.screen = original;
    assert(r.tick(1916,false) && !r.inv.frees);
    assert(r.tick(2415,false) && !r.inv.frees);
    assert(r.tick(2416,false) && r.inv.frees == 1 && !r.surface.id);
    r.inv.deferRestore = false;
    r.inv.right = phone;
    r.inv.left = {};
    r.warm(2500);
    assert(r.tick(2548) && r.surface.confirmed && r.inv.binds == 2);
    assert(r.tick(2600,false) && r.inv.screen == original);
    assert(r.tick(2616,false) && r.tick(3116,false) && r.inv.frees == 2);
}

void wrong_object() {
    Run r;
    r.inv.left = {};
    assert(r.tick(1000) && !r.tick(2501));
    assert(!r.inv.allocs && !r.inv.binds && !r.inv.draws && r.inv.screen == original);
}

void draw_errors() {
    for (bool failDraw : {true,false}) {
        Run r;
        r.open();
        r.inv.drawFails = failDraw;
        r.inv.failResetOnce = !failDraw;
        assert(!r.tick(1064) && r.inv.target == 0);
        assert(r.tick(1080,false) && r.inv.screen == original);
        assert(r.tick(1096,false) && r.tick(1596,false) && r.inv.frees == 1);
    }
}

void lost_ownership() {
    for (bool confirmed : {true,false}) {
        Run r;
        r.inv.deferAttach = !confirmed;
        r.warm();
        if (confirmed) assert(r.tick(1048) && r.surface.confirmed);
        r.inv.screen = competing;
        assert(!r.tick(1064));
        assert(r.tick(1080,false) && r.tick(1580,false));
        assert(r.inv.screen == competing && !r.inv.restores && r.inv.frees == 1);
    }
}

void uncertain_ownership() {
    Run r;
    r.open();
    r.inv.exists = std::nullopt;
    assert(r.tick(1100,false) && r.tick(2100,false));
    assert(!r.inv.frees && !r.inv.restores && r.inv.screen == mine);
    r.inv.exists = true;
    assert(r.tick(2200,false) && r.inv.screen == original);
    assert(r.tick(2216,false) && r.tick(2716,false) && r.inv.frees == 1);
}
} // namespace

int main() {
    deferred_display();
    restore_and_reopen();
    wrong_object();
    draw_errors();
    lost_ownership();
    uncertain_ownership();
    std::cout << "Handset surface tests passed\n";
}
