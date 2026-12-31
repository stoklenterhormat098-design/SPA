#pragma once
#include <stdint.h>
namespace d4 {
enum TouchAction : uint32_t { TouchDown, TouchMove, TouchUp, TouchCancel, TouchCancelAll };
struct TouchEvent {
    uint32_t id, action;
    float x, y; // Local coordinates, clamped to [0,1].
    int64_t timeMs; // Android uptime, in milliseconds.
};
struct TouchApi {
    uint32_t version, size;
    void *context;
    int (*add)(void*,uint32_t,const char*,float,float,float,float);
    int (*poll)(void*,TouchEvent*);
};
static_assert(sizeof(TouchEvent)==24 && sizeof(TouchApi)==32,"64-bit touch ABI required");
inline const TouchApi* touchApi=nullptr;
// RC129: no fixed number of buttons. Use a unique nonzero uint32_t per button.
// Register during layout only. Return false on invalid input or allocation failure.
inline bool touchButton(uint32_t id,const char* label,float cx,float cy,float width,float height){
    return touchApi && touchApi->add(touchApi->context,id,label,cx,cy,width,height)>0;
}
inline bool pollTouch(TouchEvent& e){
    return touchApi && touchApi->poll(touchApi->context,&e)>0;
}
}
// Optional export for direct D4 and ScriptHookV shim builds. Define once per library.
#define D4_TOUCH(layout) \
extern "C" __attribute__((visibility("default"))) int d4_touch_v1(const d4::TouchApi* p){ \
    if(!p||p->version!=1||p->size<sizeof(d4::TouchApi)||!p->add||!p->poll)return 0; \
    d4::touchApi=p;return (layout)()?1:0; \
}
