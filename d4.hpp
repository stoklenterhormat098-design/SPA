#pragma once
#include <stdint.h>
#include "hashes.h"
namespace d4 {
struct Api {
 uint32_t version,size;
 uint64_t reserved0;
 void *reserved1;
 void (*log)(const char*);
 void *reserved2;
 const char *directory;
 uint64_t (*invoke)(uint64_t,int,const uint64_t*);
 long long (*milliseconds)();
 uint32_t (*lookup)(uint64_t);
 uint64_t* result;
 volatile uint32_t* frame;
 void *reserved3;
};
static_assert(sizeof(Api)==96,"Android ARM64 required");
inline const Api* api=nullptr;
inline bool ready=false;
inline uint32_t engine=0;
inline bool available(uint64_t hash){return api&&api->lookup&&api->lookup(hash)!=0;}
inline bool invokeHash(uint64_t hash,int count,const uint64_t* args,uint64_t &result){
 result=0;
 if(!api||!api->lookup||!api->invoke||count<0||count>32||(count&&!args))return false;
 const uint32_t token=api->lookup(hash);
 if(!token)return false;
 result=api->invoke(token,count,args);
 return true;
}
inline uint32_t bits(float v){uint32_t n;__builtin_memcpy(&n,&v,4);return n;}
inline float real(uint32_t n){float f;__builtin_memcpy(&f,&n,4);return f;}
template<uint64_t Hash,typename ...T> uint64_t call(T...value){
 static_assert(sizeof...(T)<=32);
 static const uint32_t token=api->lookup(Hash);
 if(!token)return 0;
 const uint64_t words[]={uint64_t(value)...,0};
 return api->invoke(token,sizeof...(T),words);
}
// Check all required native hashes once at startup, before accepting the plugin.
template<uint64_t... H> inline bool supports(){
 static_assert(sizeof...(H)>0);
 return api && api->lookup && ((api->lookup(H)!=0) && ...);
}
inline int player(){return int(call<PLAYER_ID>());}
inline int ped(){return int(call<PLAYER_PED_ID>());}
inline int vehicle(){return int(call<GET_VEHICLE_PED_IS_IN>(ped(),0));}
}
#define D4_PUBLIC extern "C" __attribute__((visibility("default")))
#define D4_PLUGIN(init,tick) \
 D4_PUBLIC void plugin_init(const d4::Api *p){ \
   if(!p||p->version<3||p->size<sizeof(d4::Api)||!p->lookup||!p->invoke||!p->milliseconds)return; \
   d4::api=p; d4::ready=init(); \
 } \
 D4_PUBLIC int d4_shv_v1(){return d4::ready?1:0;} \
 D4_PUBLIC void plugin_tick(void*,uint64_t){if(d4::ready)tick();}

#include "d4_plugin_v2.h"
// Declare the native dependencies of this plugin in one translation unit.
// The kit reads this section from a compiled ELF file without running it.
#define D4_PLUGIN_V2(init,tick,period,...) \
 static_assert((period)>=0 && (period)<=0x7fffffff,"Interval must be 0..2147483647 ms"); \
 static const uint64_t d4Required132[] __attribute__((section(".d4.required"),used))={__VA_ARGS__}; \
 static int d4Start132(const void *host,uint32_t build){ \
   auto *p=static_cast<const d4::Api*>(host); \
   if(!p||p->version<3||p->size<sizeof(d4::Api)||!p->lookup||!p->invoke||!p->milliseconds)return 0; \
   d4::api=p;d4::engine=build;d4::ready=init();return d4::ready?1:0; \
 } \
 D4_PUBLIC const D4PluginV2* d4_plugin_v2(){ \
   static const D4PluginV2 descriptor={2,sizeof(D4PluginV2),period,sizeof(d4Required132)/sizeof(uint64_t),d4Required132,d4Start132,tick}; \
   return &descriptor; \
 }
