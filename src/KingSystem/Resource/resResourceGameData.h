// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"

namespace al {
class ByamlIter;
} // namespace al

namespace ksys::gdt {
struct FlagDebugData;
struct FlagProperties;
} // namespace ksys::gdt

namespace ksys::res {

class GameData {
  public:
    static bool loadDebugData(gdt::FlagDebugData* data, const al::ByamlIter& iter);
    static bool loadFlagProperties(gdt::FlagProperties* properties, const al::ByamlIter& iter);
};

} // namespace ksys::res
