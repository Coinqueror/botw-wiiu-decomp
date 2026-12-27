// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"
#include "utility/aglParameterList.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class MaterialTable {
  public:
    static constexpr s32 kNumMaterials = 36;
    static constexpr s32 kNumSubMaterials = 12;
    static constexpr u32 kMaterialToTextFn = 0x0332f278u;
    static constexpr u32 kFrameHeapCreateFn = 0x030a8734u;
    static constexpr u32 kOperatorNewHeapFn = 0x0308e5a0u;
    static constexpr u32 kFormatSubMatStrFn = 0x034c8214u;
    static constexpr u32 kApplyArchiveMaterialFn = 0x034c6ddcu;
    static constexpr u32 kApplyArchiveSubMaterialFn = 0x034c6fc4u;
    static constexpr u32 kTempFixedStrVtable = 0x102cc72cu;
    static constexpr u32 kSubMatParamVtable = 0x102cc75cu;

    struct Values : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::Vector2f> values[kNumMaterials];
    };
    BOTW_CHECK_SIZE(Values, 0x2ec);

    struct SubValues : public agl::utl::IParameterObj {
        agl::utl::Parameter<sead::FixedSafeString<32>> values[kNumSubMaterials];
        be<s32> num_values;
    };
    BOTW_CHECK_SIZE(SubValues, 0x2c0);
    BOTW_CHECK_OFFSET(SubValues, num_values, 0x2bc);

    void loadMaterialTable(sead::Heap* heap, agl::utl::ResParameterArchive* archive);
    void loadSubMaterialTable(sead::Heap* heap, agl::utl::ResParameterArchive* archive);

    agl::utl::IParameterIO mMaterialTablePIO;
    agl::utl::ParameterList mMaterialTablePList;
    Values mMaterialTable[kNumMaterials];

    agl::utl::IParameterIO mSubMaterialTablePIO;
    agl::utl::ParameterList mSubMaterialTablePList;
    SubValues mSubMaterialTable[kNumMaterials];
    agl::utl::ParameterList mSoundSubMaterialTablePList;
    SubValues mSoundSubMaterialTable[kNumMaterials];
    agl::utl::ParameterList mSoundMatchingSubMaterialTablePList;
    SubValues mSoundMatchingSubMaterialTable[kNumMaterials];
};
BOTW_CHECK_OFFSET(MaterialTable, mMaterialTablePList, 0x18c);
BOTW_CHECK_OFFSET(MaterialTable, mMaterialTable, 0x1b0);
BOTW_CHECK_OFFSET(MaterialTable, mSubMaterialTablePIO, 0x6ae0);
BOTW_CHECK_OFFSET(MaterialTable, mSubMaterialTablePList, 0x6c6c);
BOTW_CHECK_OFFSET(MaterialTable, mSubMaterialTable, 0x6c90);
BOTW_CHECK_OFFSET(MaterialTable, mSoundSubMaterialTablePList, 0xcf90);
BOTW_CHECK_OFFSET(MaterialTable, mSoundSubMaterialTable, 0xcfb4);
BOTW_CHECK_OFFSET(MaterialTable, mSoundMatchingSubMaterialTablePList, 0x132b4);
BOTW_CHECK_OFFSET(MaterialTable, mSoundMatchingSubMaterialTable, 0x132d8);

} // namespace ksys::phys
