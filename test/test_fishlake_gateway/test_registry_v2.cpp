#include "FishlakeRegistryV2.h"
#include <cassert>
int main(){
 flv2::Registry r{};r.revision=1;flv2::seal(r);assert(flv2::stored(r));assert(!flv2::contains(r,42));
 r.count=2;r.entries[0]={42,5,1,0};r.entries[1]={55,15,0,0};flv2::seal(r);
 assert(flv2::stored(r));assert(flv2::route(r,42,flv2::HUB,flv2::HUB,0,true));assert(!flv2::route(r,42,flv2::HUB,flv2::HUB,0,false));assert(!flv2::route(r,99,flv2::HUB,flv2::HUB,0,true));
 auto old=r;r.entries[1].node=42;assert(!flv2::valid(r));r=old;r.entries[0].node=flv2::HUB;assert(!flv2::valid(r));r=old;r.count=0;r.revision++;flv2::seal(r);assert(flv2::stored(r));assert(!flv2::contains(r,42));assert(!flv2::same(r,old));r.checksum++;assert(!flv2::stored(r));
}
