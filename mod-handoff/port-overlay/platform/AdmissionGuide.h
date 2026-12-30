// GPL-3.0-or-later. Display calculations, matching CPerson::FeelingAboutEntryFee.
#pragma once
#include <cstdint>
#include <cmath>
namespace admission {
struct Bands { uint32_t ideal, cheap, complain, refuse; };
inline Bands Calculate(uint32_t points,uint32_t divisor,uint32_t offset,float cheap,float complain,float refuse) {
    const uint32_t ideal=offset+(divisor?points/divisor:points);
    return {ideal,static_cast<uint32_t>(std::floor(float(ideal)*cheap)),
        static_cast<uint32_t>(std::ceil(float(ideal)*complain)),
        static_cast<uint32_t>(std::ceil(float(ideal)*refuse))};
}
struct Summary { Bands typical; uint32_t idealLow, idealHigh; };
inline Summary Summarize(uint32_t points,uint32_t base,uint32_t offset,float cheap,float complain,float refuse) {
    const uint32_t count=(base>>1)+1;
    const auto low=Calculate(points,base+count-1,offset,cheap,complain,refuse);
    const auto high=Calculate(points,base,offset,cheap,complain,refuse);
    const auto typical=Calculate(points,base+count/2,offset,cheap,complain,refuse);
    return {typical,low.ideal,high.ideal};
}
}
