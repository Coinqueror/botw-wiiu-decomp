// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Cooking/cookManager.h"

#include <cmath>
#include <limits>

namespace uking {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kInfoDataInstance = 0x1046ca84u;
constexpr u32 kInfoDataHasTagByIter = 0x0310e678u;
constexpr u32 kInfoDataHasTagByName = 0x0310e844u;
constexpr u32 kInfoDataTryGetIterByHash = 0x0311093cu;
constexpr u32 kByamlIterCtor = 0x0396bd98u;
constexpr u32 kByamlIterSetData = 0x0396bdd8u;
constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
constexpr u32 kByamlTryGetUIntByKey = 0x0396c540u;
constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
constexpr u32 kByamlTryGetIntByIndex = 0x0396cbccu;
constexpr u32 kByamlTryGetUIntByIndex = 0x0396cc68u;
constexpr u32 kByamlTryGetFloatByIndex = 0x0396cd04u;
constexpr u32 kGlobalRandomInstance = 0x1046c948u;
constexpr u32 kRandomGetU32 = 0x030c499cu;
constexpr u32 kHashCrc32CalcStringHash = 0x030c5d30u;
constexpr u32 kTreeMapInitDeleter = 0x02dbbff4u;
constexpr u32 kTreeMapClear = 0x02dbc09cu;
constexpr u32 kTreeMapFind = 0x02dbc15cu;
constexpr u32 kTreeMapInsert = 0x02dbc19cu;
constexpr u32 kHeapAlloc = 0x0308e5a0u;
constexpr u32 kSafeStrAssignOp = 0x030b0cb8u;
constexpr u32 kBufferedStrFormat = 0x030b0e10u;
constexpr u32 kBufferedStrAssureTerm = 0x030b0fbcu;
constexpr u32 kLoadArgCtor = 0x037e5bfcu;
constexpr u32 kLoadArgDtor = 0x037e5be8u;
constexpr u32 kResMgrTryLoad = 0x037e6210u;
constexpr u32 kConstructArray = 0x0420cbd8u;
constexpr u32 kIngredientCtor = 0x02dbbdb4u;
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kCrc32TableBase = 0x10527b9cu;
constexpr u32 kEffectNameIdTable = 0x10527d14u;
constexpr u32 kTreeMapAllocParams = 0x101ea298u;
constexpr u32 kTreeMapNodeVtable = 0x101ea3acu;
constexpr u32 kLoadPathVtable = 0x101ea35cu;
constexpr u32 kResLoadGuard = 0x10485eecu;
constexpr u32 kResLoadGuardSlot = 0x104868ecu;
constexpr u32 kResLoadGuardVtable = 0x101ea31cu;

constexpr u32 kTagCookEnemy = 0xeb6cd85eu;
constexpr u32 kTagCookEMedicine = 0xefb9041du;
constexpr u32 kTagCookFailure = 0x79d08644u;
constexpr u32 kTagCookLowPrice = 0xd91ead02u;
constexpr u32 kTagCookSpice = 0x37921275u;

constexpr u32 kCookItemReset = 0x02db73e4u;
constexpr u32 kFindIngredientByName = 0x02db73ecu;
constexpr u32 kFindIngredientByTag = 0x02db7480u;
constexpr u32 kIsCookFailure = 0x02db7690u;
constexpr u32 kCookCalcIngredientsBoost = 0x02db7714u;
constexpr u32 kCookFail = 0x02db7fa4u;
constexpr u32 kHasMonsterExtract = 0x02db81ccu;
constexpr u32 kCookHandleMonsterExtract = 0x02db8354u;
constexpr u32 kCookHandleCrit = 0x02db85acu;
constexpr u32 kCookCalcCritBoost = 0x02db88bcu;
constexpr u32 kCookCalcSpiceBoost = 0x02db8a44u;
constexpr u32 kCookCalcRecipeBoost = 0x02db8df4u;
constexpr u32 kCookAdjustItem = 0x02db8eacu;
constexpr u32 kCookCalcItemPrice = 0x02db90c8u;

template <u32 GuestAddr> inline const char* rodataStr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return botw::guest_to_host<const char>(GuestAddr);
#else
    return literal;
#endif
}

inline void bufferedStringCopyWithMemMove(sead::BufferedSafeString& dst,
                                          const sead::SafeString& src) {
    char* dst_buf = const_cast<char*>(dst.cstr());
    src.callAssureTermination();
    const char* src_buf = src.cstr();
    if (dst_buf != src_buf) {
        src.callAssureTermination();
        const u8 null_ch = static_cast<u8>(*botw::guest_to_host<u8>(kNullCharAddr));
        const char* p = src.cstr();
        s32 len = 0;
        if (static_cast<u8>(p[0]) != null_ch) {
            for (;;) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                if (static_cast<u8>(p[len]) == null_ch)
                    break;
            }
        }
        const s32 buf_size = static_cast<s32>(dst.mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(kOSBlockMove, dst_buf, src_buf, static_cast<u32>(len), 0);
        dst_buf[len] = static_cast<char>(null_ch);
    }
}

inline void bufferedStringCopyFromCStrAndHash(sead::BufferedSafeString& dst, be<u32>& out_hash,
                                              const char* cstr) {
    botw::GuestLocal<sead::SafeString> ss(cstr);
    bufferedStringCopyWithMemMove(dst, *ss);
    dst.callAssureTermination();
    out_hash = botw::abi::call<u32>(kHashCrc32CalcStringHash, dst.cstr());
}
#endif

s32 ppcFctiwz(f32 x) {
    if (std::isnan(x) || x <= -2147483648.0f)
        return std::numeric_limits<s32>::min();
    if (x >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    return static_cast<s32>(x);
}

#if BOTW_GUEST_LAYOUT
u32 globalRandomU32() {
    void* rng = *botw::guest_to_host<gptr<void>>(kGlobalRandomInstance);
    return botw::abi::call<u32>(kRandomGetU32, rng);
}

char guestNullChar() { return static_cast<char>(*botw::guest_to_host<u8>(kNullCharAddr)); }

bool safeStringIsEmpty(const sead::SafeString& s) {
    return static_cast<u8>(s.cstr()[0]) == static_cast<u8>(guestNullChar());
}

bool safeStringEquals(const sead::SafeString& lhs, const sead::SafeString& rhs,
                      bool double_assure_lhs = true) {
    lhs.callAssureTermination();
    if (double_assure_lhs)
        lhs.callAssureTermination();
    const char* a = lhs.cstr();
    rhs.callAssureTermination();
    const char* b = rhs.cstr();
    if (a == b)
        return true;
    const u8 null_ch = static_cast<u8>(guestNullChar());
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == null_ch)
            return true;
    }
    return false;
}

void bufferedStringCopyFrom(sead::BufferedSafeString& dst, const sead::SafeString& src,
                            bool assure_dst_after = false) {
    src.callAssureTermination();
    char* dst_buf = const_cast<char*>(dst.cstr());
    const char* src_buf = src.cstr();
    if (dst_buf != src_buf) {
        src.callAssureTermination();
        const u8 null_ch = static_cast<u8>(guestNullChar());
        const char* p = src.cstr();
        s32 len = 0;
        if (static_cast<u8>(p[0]) != null_ch) {
            for (;;) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                if (static_cast<u8>(p[len]) == null_ch)
                    break;
            }
        }
        const s32 buf_size = static_cast<s32>(dst.mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(kOSBlockMove, dst_buf, src_buf, static_cast<u32>(len), 0);
        dst_buf[len] = static_cast<char>(null_ch);
    }
    if (assure_dst_after)
        dst.callAssureTermination();
}
#endif

} // namespace

void CookItem::reset() {
#if BOTW_GUEST_LAYOUT
    const char null_ch = guestNullChar();
    const_cast<char*>(actor_name.cstr())[0] = null_ch;
    life_recover = 0.0f;
    effect_time = 0;
    is_crit = false;
    sell_price = 0;
    effect_id = CookEffectId::None;
    vitality_boost = 0.0f;
    for (s32 i = 0; i < CookingMgr::NumIngredientsMax; ++i) {
        const_cast<char*>(ingredients[i].cstr())[0] = null_ch;
    }
#else
    life_recover = 0.0f;
    effect_time = 0;
    is_crit = false;
    sell_price = 0;
    effect_id = CookEffectId::None;
    vitality_boost = 0.0f;
#endif
}

CookEffectId CookingMgr::getCookEffectId(u32 name_hash) const {
#if BOTW_GUEST_LAYOUT
    const auto* table = botw::guest_to_host<be<u32>>(kCrc32TableBase);
    if (name_hash == static_cast<u32>(table[0]))
        return CookEffectId::LifeRecover;
    if (name_hash == static_cast<u32>(table[1]))
        return CookEffectId::ExGutsMaxUp;
    if (name_hash == static_cast<u32>(table[2]))
        return CookEffectId::GutsRecover;
    if (name_hash == static_cast<u32>(table[3]))
        return CookEffectId::LifeMaxUp;
    if (name_hash == static_cast<u32>(table[4]))
        return CookEffectId::ResistHot;
    if (name_hash == static_cast<u32>(table[5]))
        return CookEffectId::ResistCold;
    if (name_hash == static_cast<u32>(table[6]))
        return CookEffectId::ResistElectric;
    if (name_hash == static_cast<u32>(table[7]))
        return CookEffectId::MovingSpeed;
    if (name_hash == static_cast<u32>(table[8]))
        return CookEffectId::AttackUp;
    if (name_hash == static_cast<u32>(table[9]))
        return CookEffectId::DefenseUp;
    if (name_hash == static_cast<u32>(table[10]))
        return CookEffectId::Quietness;
    if (name_hash == static_cast<u32>(table[11]))
        return CookEffectId::Fireproof;
    return CookEffectId::None;
#else
    (void)name_hash;
    return CookEffectId::None;
#endif
}

CookEffectId CookingMgr::getCookEffectIdFromTreeMap(u32 name_hash) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<be<u32>> key{name_hash};
    const auto* node = botw::abi::call<const EffectTreeMapNode*>(
        kTreeMapFind, &mCookingEffectNameIdMap,
        static_cast<const EffectTreeMapNode*>(mCookingEffectNameIdMap.root), key.ptr());
    if (node)
        return static_cast<CookEffectId>(node->value);
    return CookEffectId::None;
#else
    (void)name_hash;
    return CookEffectId::None;
#endif
}

CookEffectId CookingMgr::getCookEffectIdByName(const sead::SafeString& effect_name) const {
#if BOTW_GUEST_LAYOUT
    effect_name.callAssureTermination();
    const u32 hash = botw::abi::call<u32>(kHashCrc32CalcStringHash, effect_name.cstr());
    return getCookEffectIdFromTreeMap(hash);
#else
    (void)effect_name;
    return CookEffectId::None;
#endif
}

bool CookingMgr::findIngredientByName(IngredientArray& ingredients, u32 name_hash,
                                      s32 num_ingredients) const {
    for (s32 i = 0; i < num_ingredients; ++i) {
        Ingredient& ing =
            ingredients.mBuffer[static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax) ? i : 0];
        if (!static_cast<bool>(ing.used_in_recipe) &&
            static_cast<u32>(ing.name_hash) == name_hash) {
            ing.used_in_recipe = true;
            return true;
        }
    }
    return false;
}

bool CookingMgr::findIngredientByTag(IngredientArray& ingredients, u32 tag_hash,
                                     s32 num_ingredients) const {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < num_ingredients; ++i) {
        Ingredient& ing =
            ingredients.mBuffer[static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax) ? i : 0];
        if (static_cast<bool>(ing.used_in_recipe))
            continue;
        void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);
        if (botw::abi::call<bool>(kInfoDataHasTagByIter, info, &ing.actor_data, tag_hash)) {
            ing.used_in_recipe = true;
            return true;
        }
    }
    return false;
#else
    (void)ingredients;
    (void)tag_hash;
    (void)num_ingredients;
    return false;
#endif
}

bool CookingMgr::isMedicine(const CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    if (safeStringIsEmpty(cook_item.actor_name))
        return false;
    cook_item.actor_name.callAssureTermination();
    void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);
    return botw::abi::call<bool>(kInfoDataHasTagByName, info, cook_item.actor_name.cstr(),
                                 kTagCookEMedicine);
#else
    (void)cook_item;
    return false;
#endif
}

bool CookingMgr::isCookFailure(const CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    if (safeStringIsEmpty(cook_item.actor_name))
        return false;
    cook_item.actor_name.callAssureTermination();
    void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);
    return botw::abi::call<bool>(kInfoDataHasTagByName, info, cook_item.actor_name.cstr(),
                                 kTagCookFailure);
#else
    (void)cook_item;
    return false;
#endif
}

bool CookingMgr::hasMonsterExtract(const IngredientArray& ingredients) const {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < NumIngredientsMax; ++i) {
        const Ingredient& ing = ingredients.mBuffer[i];
        const CookIngredient* arg = ing.arg;
        if (!arg)
            continue;
        if (safeStringEquals(arg->name, mMonsterExtractName, true))
            return true;
    }
    return false;
#else
    (void)ingredients;
    return false;
#endif
}

void CookingMgr::cookFail(CookItem& cook_item) {
#if BOTW_GUEST_LAYOUT
    if (safeStringIsEmpty(cook_item.actor_name))
        bufferedStringCopyFrom(cook_item.actor_name, mFailActorName, false);

    f32 life_recover;
    if (safeStringEquals(cook_item.actor_name, mFailActorName, true)) {
        cook_item.effect_time = 0;
        const f32 min_recovery = static_cast<f32>(static_cast<s32>(mFailActorLifeRecover));
        const f32 cur = static_cast<f32>(cook_item.life_recover);
        life_recover = (cur - min_recovery >= 0.0f) ? cur : min_recovery;
    } else {
        cook_item.effect_time = 0;
        life_recover = static_cast<f32>(static_cast<s32>(mStoneFoodActorLifeRecover));
    }

    cook_item.life_recover = life_recover;
    cook_item.vitality_boost = 0.0f;
    cook_item.effect_id = CookEffectId::None;
    cook_item.sell_price = 2;
#else
    (void)cook_item;
#endif
}

void CookingMgr::cookCalcItemPrice(const IngredientArray& ingredients, CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    cook_item.sell_price = 0;

    if (safeStringEquals(mFairyTonicName, cook_item.actor_name, true)) {
        cook_item.sell_price = 2;
        return;
    }

    botw::GuestLocal<be<s32>> int_val{0};
    s32 max_price = 0;
    s32 mult_idx = 0;

    for (s32 i = 0; i < NumIngredientsMax; ++i) {
        const Ingredient& ing = ingredients.mBuffer[i];
        const CookIngredient* arg = ing.arg;
        if (!arg)
            break;

        void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);
        if (botw::abi::call<bool>(kInfoDataHasTagByIter, info, &ing.actor_data, kTagCookLowPrice)) {
            const s32 count = static_cast<s32>(arg->count);
            mult_idx += count;
            cook_item.sell_price = static_cast<s32>(cook_item.sell_price) + count;
            max_price += count;
        } else {
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("itemSellingPrice"))) {
                const s32 count = static_cast<s32>(arg->count);
                mult_idx += count;
                cook_item.sell_price =
                    static_cast<s32>(cook_item.sell_price) + static_cast<s32>(*int_val) * count;
            }
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("itemBuyingPrice"))) {
                max_price += static_cast<s32>(*int_val) * static_cast<s32>(arg->count);
            }
        }
    }

    s32 sell_price = static_cast<s32>(cook_item.sell_price);
    if (mult_idx >= 1) {
        const u32 idx = static_cast<u32>(mult_idx - 1);
        const f32 mult = static_cast<f32>(
            mIngredientNumMultipliers[idx < static_cast<u32>(NumIngredientsMax) ? idx : 0u]);
        sell_price = ppcFctiwz(static_cast<f32>(sell_price) * mult);
    }

    if (sell_price >= 1) {
        const s32 rem = sell_price % 10;
        if (rem != 0)
            sell_price = sell_price - rem + 10;
    }

    if (max_price < sell_price)
        sell_price = max_price;
    if (sell_price < 2)
        sell_price = 2;
    cook_item.sell_price = sell_price;
#else
    (void)ingredients;
    (void)cook_item;
#endif
}

void CookingMgr::cookCalcIngredientsBoost(const IngredientArray& ingredients,
                                          CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    const bool is_med = isMedicine(cook_item);
    const bool is_fairy_tonic = safeStringEquals(mFairyTonicName, cook_item.actor_name, true);

    s32 effect_counts[NumEffectSlots]{};
    s32 cure_levels[NumEffectSlots]{};

    s32 stamina_boost = 0;
    s32 life_boost = 0;
    s32 time_boost = 0;
    s32 total_count = 0;
    s32 life_recover = 0;
    botw::GuestLocal<be<s32>> int_val{0};
    botw::GuestLocal<gptr<const char>> string_val{nullptr};

    for (s32 i = 0; i < NumIngredientsMax; ++i) {
        const Ingredient& ing = ingredients.mBuffer[i];
        const CookIngredient* arg = ing.arg;
        if (!arg)
            break;

        const s32 count = static_cast<s32>(arg->count);
        total_count += count;

        void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);
        if (botw::abi::call<bool>(kInfoDataHasTagByIter, info, &ing.actor_data, kTagCookEnemy)) {
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("cookSpiceBoostEffectiveTime")) &&
                static_cast<s32>(*int_val) > 0) {
                time_boost += static_cast<s32>(*int_val) * count;
            }
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("cookSpiceBoostMaxHeartLevel")) &&
                static_cast<s32>(*int_val) > 0) {
                life_boost += static_cast<s32>(*int_val) * count;
            }
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("cookSpiceBoostStaminaLevel")) &&
                static_cast<s32>(*int_val) > 0) {
                stamina_boost += static_cast<s32>(*int_val) * count;
            }
        } else {
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("cureItemHitPointRecover")) &&
                static_cast<s32>(*int_val) > 0) {
                life_recover += static_cast<s32>(*int_val) * count;
            }
            if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                      botw::guest_rodata_cstr("cureItemEffectLevel")) &&
                static_cast<s32>(*int_val) > 0) {
                *string_val = nullptr;
                if (ing.actor_data.tryGetStringByKey(
                        reinterpret_cast<const char**>(string_val.ptr()),
                        botw::guest_rodata_cstr("cureItemEffectType"))) {
                    botw::GuestLocal<sead::SafeString> effect_name(
                        static_cast<const char*>(*string_val));
                    const CookEffectId effect_id = getCookEffectIdByName(*effect_name);
                    if (effect_id != CookEffectId::None) {
                        const u32 idx =
                            static_cast<u32>(effect_id) < static_cast<u32>(NumEffectSlots)
                                ? static_cast<u32>(effect_id)
                                : 0u;
                        effect_counts[idx] += count;
                        cure_levels[idx] += static_cast<s32>(*int_val) * count;
                    }
                }
            }
        }
    }

    const f32 life_boost_f = static_cast<f32>(life_boost);
    const f32 stamina_boost_f = static_cast<f32>(stamina_boost);
    const s32 base_time = total_count * 30;
    bool effect_found = false;

    for (s32 i = 0; i < NumEffectSlots; ++i) {
        const s32 effect_count = effect_counts[i];
        if (effect_count <= 0)
            continue;
        if (effect_found) {
            effect_found = false;
            cook_item.vitality_boost = 0.0f;
            cook_item.effect_id = CookEffectId::None;
            cook_item.effect_time = 0;
            break;
        }

        const CookingEffectEntry& entry = mCookingEffectEntries[i];
        cook_item.vitality_boost =
            static_cast<f32>(cure_levels[i]) * static_cast<f32>(entry.multiplier);

        const auto effect_id = static_cast<CookEffectId>(i);
        cook_item.effect_id = effect_id;

        const s32 boost_time = static_cast<s32>(entry.boost_time);
        if (boost_time > 0)
            cook_item.effect_time = time_boost + base_time + boost_time * effect_count;

        if (effect_id == CookEffectId::LifeMaxUp) {
            cook_item.vitality_boost = static_cast<f32>(cook_item.vitality_boost) + life_boost_f;
        } else if (effect_id == CookEffectId::GutsRecover ||
                   effect_id == CookEffectId::ExGutsMaxUp) {
            cook_item.vitality_boost = static_cast<f32>(cook_item.vitality_boost) + stamina_boost_f;
        }

        effect_found = true;
    }

    if (effect_found && is_fairy_tonic) {
        effect_found = false;
        cook_item.vitality_boost = 0.0f;
        cook_item.effect_id = CookEffectId::None;
        cook_item.effect_time = 0;
    }

    if (is_med && !effect_found)
        bufferedStringCopyFrom(cook_item.actor_name, mFailActorName, false);

    if (isCookFailure(cook_item)) {
        cook_item.life_recover =
            static_cast<f32>(life_recover) * static_cast<f32>(mFailActorLifeRecoverMultiplier);
    } else if (effect_found) {
        cook_item.life_recover =
            static_cast<f32>(life_recover) * static_cast<f32>(mLifeRecoverMultiplier);
    } else {
        cook_item.life_recover =
            static_cast<f32>(life_recover) *
            static_cast<f32>(getCookingEffectEntry(CookEffectId::LifeRecover).multiplier);
    }

    const CookEffectId final_effect = static_cast<CookEffectId>(cook_item.effect_id);
    if (final_effect != CookEffectId::None) {
        const f32 max_v =
            static_cast<f32>(static_cast<s32>(getCookingEffectEntry(final_effect).max));
        if (static_cast<f32>(cook_item.vitality_boost) > max_v)
            cook_item.vitality_boost = max_v;
    }
#else
    (void)ingredients;
    (void)cook_item;
#endif
}

void CookingMgr::cookHandleMonsterExtract([[maybe_unused]] const IngredientArray& ingredients,
                                          CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    s32 effect_min = 0;
    s32 effect_max = 4;

    if (!(static_cast<f32>(cook_item.life_recover) > 0.0f) ||
        static_cast<CookEffectId>(cook_item.effect_id) == CookEffectId::LifeMaxUp) {
        effect_min = 2;
    }

    if (static_cast<CookEffectId>(cook_item.effect_id) == CookEffectId::None)
        effect_max = 2;

    const u32 range = static_cast<u32>(effect_max - effect_min);
    const s32 roll =
        static_cast<s32>((static_cast<u64>(globalRandomU32()) * range) >> 32) + effect_min;

    switch (roll) {
    case 0:
        cook_item.life_recover =
            static_cast<f32>(cook_item.life_recover) +
            static_cast<f32>(static_cast<s32>(
                getCookingEffectEntry(CookEffectId::LifeRecover).super_success_amount));
        break;
    case 1:
        cook_item.life_recover = static_cast<f32>(
            static_cast<s32>(getCookingEffectEntry(CookEffectId::LifeRecover).min));
        break;
    case 2:
        if (static_cast<CookEffectId>(cook_item.effect_id) != CookEffectId::None) {
            f32 vit = static_cast<f32>(cook_item.vitality_boost);
            if (vit > 0.0f && vit < 1.0f) {
                vit = 1.0f;
                cook_item.vitality_boost = vit;
            }
            const s32 super_success_amount = static_cast<s32>(
                getCookingEffectEntry(static_cast<CookEffectId>(cook_item.effect_id))
                    .super_success_amount);
            cook_item.vitality_boost = static_cast<f32>(ppcFctiwz(vit) + super_success_amount);
        }
        break;
    case 3:
        if (static_cast<CookEffectId>(cook_item.effect_id) != CookEffectId::None) {
            const s32 min_v = static_cast<s32>(
                getCookingEffectEntry(static_cast<CookEffectId>(cook_item.effect_id)).min);
            cook_item.vitality_boost = static_cast<f32>(min_v);
        }
        break;
    default:
        break;
    }

    if (static_cast<s32>(cook_item.effect_time) >= 1) {
        const u32 time_roll = static_cast<u32>((static_cast<u64>(globalRandomU32()) * 3u) >> 32);
        if (time_roll == 0u)
            cook_item.effect_time = 60;
        else if (time_roll == 1u)
            cook_item.effect_time = 600;
        else if (time_roll == 2u)
            cook_item.effect_time = 1800;
    }
#else
    (void)cook_item;
#endif
}

void CookingMgr::cookHandleCrit([[maybe_unused]] const IngredientArray& ingredients,
                                CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    enum Bonus : u32 {
        LifeBonus = 0,
        VitalityBonus = 1,
        TimeBonus = 2,
    };

    Bonus bonus = LifeBonus;
    cook_item.is_crit = true;

    const auto& life_entry = getCookingEffectEntry(CookEffectId::LifeRecover);
    const f32 life_recover_max = static_cast<f32>(static_cast<s32>(life_entry.max));
    const bool life_recover_maxed = !(static_cast<f32>(cook_item.life_recover) < life_recover_max);

    const CookEffectId effect_id = static_cast<CookEffectId>(cook_item.effect_id);
    if (effect_id != CookEffectId::None) {
        s32 vitality_bonus = ppcFctiwz(static_cast<f32>(cook_item.vitality_boost));
        if (vitality_bonus < 1)
            vitality_bonus = 1;

        const s32 vitality_bonus_max = static_cast<s32>(getCookingEffectEntry(effect_id).max);
        const bool vitality_bonus_maxed = vitality_bonus >= vitality_bonus_max;

        switch (effect_id) {
        case CookEffectId::LifeMaxUp:
            bonus = VitalityBonus;
            break;
        case CookEffectId::GutsRecover:
        case CookEffectId::ExGutsMaxUp:
            if (vitality_bonus_maxed)
                bonus = LifeBonus;
            else if (life_recover_maxed)
                bonus = VitalityBonus;
            else
                bonus = (globalRandomU32() >> 31) != 0u ? VitalityBonus : LifeBonus;
            break;
        default:
            if (vitality_bonus_maxed) {
                if (life_recover_maxed) {
                    bonus = TimeBonus;
                } else {
                    bonus = (globalRandomU32() >> 31) != 0u ? TimeBonus : LifeBonus;
                }
            } else if (life_recover_maxed) {
                bonus = (globalRandomU32() >> 31) != 0u ? TimeBonus : VitalityBonus;
            } else {
                bonus = static_cast<Bonus>((static_cast<u64>(globalRandomU32()) * 3u) >> 32);
            }
            break;
        }
    }

    switch (bonus) {
    case LifeBonus:
        cook_item.life_recover =
            static_cast<f32>(cook_item.life_recover) +
            static_cast<f32>(static_cast<s32>(life_entry.super_success_amount));
        break;
    case VitalityBonus:
        if (static_cast<CookEffectId>(cook_item.effect_id) != CookEffectId::None) {
            f32 vit = static_cast<f32>(cook_item.vitality_boost);
            if (vit > 0.0f && vit < 1.0f) {
                vit = 1.0f;
                cook_item.vitality_boost = vit;
            }
            const s32 super_success_amount = static_cast<s32>(
                getCookingEffectEntry(static_cast<CookEffectId>(cook_item.effect_id))
                    .super_success_amount);
            cook_item.vitality_boost = static_cast<f32>(ppcFctiwz(vit) + super_success_amount);
        }
        break;
    case TimeBonus:
        cook_item.effect_time =
            static_cast<s32>(cook_item.effect_time) + static_cast<s32>(mCritEffectTime);
        break;
    default:
        break;
    }
#else
    (void)cook_item;
#endif
}

void CookingMgr::cookCalcRecipeBoost(const al::ByamlIter& recipe_iter, CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<be<s32>> int_val{0};
    if (botw::abi::call<bool>(kByamlTryGetIntByKey, &recipe_iter, int_val.ptr(),
                              botw::guest_rodata_cstr("HB"))) {
        cook_item.life_recover =
            static_cast<f32>(cook_item.life_recover) + static_cast<f32>(static_cast<s32>(*int_val));
    }
    if (botw::abi::call<bool>(kByamlTryGetIntByKey, &recipe_iter, int_val.ptr(),
                              botw::guest_rodata_cstr("TB"))) {
        if (static_cast<s32>(cook_item.effect_time) > 0) {
            cook_item.effect_time =
                static_cast<s32>(cook_item.effect_time) + static_cast<s32>(*int_val);
        }
    }
#else
    (void)recipe_iter;
    (void)cook_item;
#endif
}

void CookingMgr::cookAdjustItem(CookItem& cook_item) const {
    f32 life_recover = static_cast<f32>(ppcFctiwz(static_cast<f32>(cook_item.life_recover)));
    cook_item.life_recover = life_recover;

    const auto& life_entry = getCookingEffectEntry(CookEffectId::LifeRecover);
    const f32 life_recover_max = static_cast<f32>(static_cast<s32>(life_entry.max));
    if (life_recover > life_recover_max) {
        life_recover = static_cast<f32>(static_cast<s32>(life_entry.max));
        cook_item.life_recover = life_recover;
    }
    if (life_recover < 0.0f) {
        life_recover = 0.0f;
        cook_item.life_recover = life_recover;
    }

    const CookEffectId effect_id = static_cast<CookEffectId>(cook_item.effect_id);
    if (effect_id == CookEffectId::None) {
        if (life_recover == 0.0f)
            cook_item.life_recover = 1.0f;
    } else {
        f32 vit = static_cast<f32>(cook_item.vitality_boost);
        if (vit > 0.0f && vit < 1.0f) {
            vit = 1.0f;
            cook_item.vitality_boost = vit;
        }

        s32 vit_i = ppcFctiwz(vit);
        const s32 vit_max = static_cast<s32>(getCookingEffectEntry(effect_id).max);
        if (vit_i > vit_max)
            vit_i = static_cast<s32>(getCookingEffectEntry(effect_id).max);

        if (effect_id == CookEffectId::GutsRecover)
            vit_i *= 200;

        f32 vit_f = static_cast<f32>(vit_i);
        cook_item.vitality_boost = vit_f;

        if (static_cast<CookEffectId>(cook_item.effect_id) == CookEffectId::LifeMaxUp) {
            const s32 vit_trunc = ppcFctiwz(vit_f);
            if ((static_cast<u32>(vit_trunc) & 3u) != 0u) {
                vit_f = static_cast<f32>((static_cast<u32>(vit_trunc) & ~3u) + 4u);
                cook_item.vitality_boost = vit_f;
            }
            if (vit_f < 4.0f) {
                vit_f = 4.0f;
                cook_item.vitality_boost = 4.0f;
            }
            cook_item.life_recover = vit_f;
        }
    }

    s32 effect_time = static_cast<s32>(cook_item.effect_time);
    if (effect_time < 0)
        effect_time = 0;
    else if (effect_time > 1800)
        effect_time = 1800;
    cook_item.effect_time = effect_time;
}

void CookingMgr::cookCalcCritBoost(const IngredientArray& ingredients, CookItem& cook_item,
                                   const BoostArg* boost_arg) const {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(kHasMonsterExtract, this, &ingredients) != 0) {
        botw::abi::call<void>(kCookHandleMonsterExtract, this, &ingredients, &cook_item);
        return;
    }

    if (!boost_arg || boost_arg->always_boost == 0) {
        if (boost_arg && boost_arg->enable_random_boost == 0)
            return;

        s32 threshold = 0;
        s32 num_ingredients = 0;
        botw::GuestLocal<be<s32>> success_rate{0};

        for (s32 i = 0; i < NumIngredientsMax; ++i) {
            const Ingredient& ingredient = ingredients.mBuffer[i];
            if (!static_cast<const void*>(ingredient.arg))
                continue;

            ++num_ingredients;

            if (botw::abi::call<s32>(kByamlTryGetIntByKey, &ingredient.actor_data,
                                     success_rate.ptr(),
                                     botw::guest_rodata_cstr("cookSpiceBoostSuccessRate")) != 0) {
                const s32 rate = static_cast<s32>(*success_rate);
                if (rate > threshold)
                    threshold = rate;
            }
        }

        if (num_ingredients >= 1)
            threshold += static_cast<s32>(mIngredientNumSuccessRates[num_ingredients - 1]);

        void* rng = *botw::guest_to_host<gptr<void>>(kGlobalRandomInstance);
        const u32 rnd = botw::abi::call<u32>(kRandomGetU32, rng);
        const s32 roll = static_cast<s32>((static_cast<u64>(rnd) * 100u) >> 32);
        if (roll >= threshold)
            return;
    }

    botw::abi::call<void>(kCookHandleCrit, this, &ingredients, &cook_item);
#else
    (void)ingredients;
    (void)cook_item;
    (void)boost_arg;
#endif
}

void CookingMgr::init(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    struct LoadArgStorage {
        u8 bytes[0x50];
    };
    struct TreeDeleter {
        u8 bytes[0x10];
    };
    struct TreeMapDeleterCallback {
        be<u32> adjustment;
        be<u32> func_addr;
    };

    botw::GuestLocal<LoadArgStorage> load_arg;
    botw::abi::call<void>(kLoadArgCtor, load_arg.ptr());

    botw::GuestLocal<sead::SafeString> requester(rodataStr<0x101ea488u>("CookingMgr"));
    auto* arg_requester =
        reinterpret_cast<sead::SafeString*>(reinterpret_cast<u8*>(load_arg.ptr()) + 0x08);
    botw::abi::call<void>(kSafeStrAssignOp, arg_requester, requester.ptr());
    reinterpret_cast<u8*>(load_arg.ptr())[0x16] = 0;

    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    path->mVtable = gptr<const void>::from_raw(0x10263950u);
    path->mStringTop = path->mBuffer;
    path->mBufferSize = 128;
    botw::abi::call<void>(kBufferedStrAssureTerm, path.ptr());
    path->mBuffer[0] = guestNullChar();
    path->mVtable = gptr<const void>::from_raw(kLoadPathVtable);
    botw::abi::call<void>(kBufferedStrFormat, path.ptr(),
                          rodataStr<0x101ea470u>("Cooking/CookData.byml"));

    void* res =
        botw::abi::call<void*>(kResMgrTryLoad, mResHandle, path.ptr(), load_arg.ptr(), nullptr);

    auto* guard = botw::guest_to_host<be<u32>>(kResLoadGuard);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *botw::guest_to_host<be<u32>>(kResLoadGuardSlot) = kResLoadGuardVtable;
    }

    if (res) {
        const u32 res_addr = botw::host_to_guest(res);
        const u32 vtbl = *botw::guest_to_host<be<u32>>(res_addr);
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0cu);
        if (botw::abi::call<s32>(fn, res) != 0) {
            void* config_data = *botw::guest_to_host<gptr<void>>(res_addr + 0x04u);
            al::ByamlIter* config_iter = mConfig;
            if (!config_iter) {
                config_iter =
                    static_cast<al::ByamlIter*>(botw::abi::call<void*>(kHeapAlloc, 8u, heap, 4));
            }
            if (config_iter) {
                config_iter =
                    botw::abi::call<al::ByamlIter*>(kByamlIterSetData, config_iter, config_data);
            }
            mConfig = config_iter;

            const auto* alloc_params =
                botw::guest_to_host<TreeMapDeleterCallback>(kTreeMapAllocParams);
            botw::GuestLocal<TreeMapDeleterCallback> deleter_callback;
            deleter_callback->adjustment = alloc_params->adjustment;
            deleter_callback->func_addr = alloc_params->func_addr;
            botw::GuestLocal<TreeDeleter> deleter;
            botw::abi::call<void>(kTreeMapInitDeleter, deleter.ptr(), &mCookingEffectNameIdMap,
                                  deleter_callback.ptr());
            if (static_cast<const void*>(mCookingEffectNameIdMap.root)) {
                botw::abi::call<void>(kTreeMapClear,
                                      static_cast<EffectTreeMapNode*>(mCookingEffectNameIdMap.root),
                                      deleter.ptr());
            }
            mCookingEffectNameIdMap.size = 0;
            mCookingEffectNameIdMap.root = nullptr;

            const auto* table = botw::guest_to_host<EffectNameIdEntry>(kEffectNameIdTable);
            for (s32 i = 0; i < NumEffects; ++i) {
                const EffectNameIdEntry& entry = table[i];
                entry.name.callAssureTermination();
                const u32 hash = botw::abi::call<u32>(kHashCrc32CalcStringHash, entry.name.cstr());
                if (static_cast<s32>(mCookingEffectNameIdMap.size) <
                    static_cast<s32>(mCookingEffectNameIdMap.capacity)) {
                    EffectTreeMapNode* node = mCookingEffectNameIdMap.free_list;
                    if (node) {
                        mCookingEffectNameIdMap.free_list = node->left;
                        node->left = nullptr;
                        node->right = nullptr;
                        node->parent_and_color = nullptr;
                        node->vtable = gptr<const void>::from_raw(kTreeMapNodeVtable);
                        node->value = entry.id;
                        node->owner = &mCookingEffectNameIdMap;
                        node->key = hash;
                    }
                    mCookingEffectNameIdMap.size =
                        static_cast<s32>(mCookingEffectNameIdMap.size) + 1;
                    EffectTreeMapNode* new_root = botw::abi::call<EffectTreeMapNode*>(
                        kTreeMapInsert, &mCookingEffectNameIdMap,
                        static_cast<EffectTreeMapNode*>(mCookingEffectNameIdMap.root), node);
                    mCookingEffectNameIdMap.root = new_root;
                    new_root->parent_and_color = gptr<EffectTreeMapNode>::from_raw(1u);
                } else {
                    botw::GuestLocal<be<u32>> key{hash};
                    EffectTreeMapNode* existing = botw::abi::call<EffectTreeMapNode*>(
                        kTreeMapFind, &mCookingEffectNameIdMap,
                        static_cast<EffectTreeMapNode*>(mCookingEffectNameIdMap.root), key.ptr());
                    if (existing)
                        existing->value = entry.id;
                }
            }

            for (s32 i = 0; i < NumEffectSlots; ++i) {
                CookingEffectEntry& effect_entry = mCookingEffectEntries[i];
                effect_entry.boost_time = 0;
                effect_entry.max = 0;
                effect_entry.min = 0;
                effect_entry.multiplier = 1.0f;
                effect_entry.super_success_amount = 0;
            }
            for (s32 i = 0; i < NumIngredientsMax; ++i)
                mIngredientNumMultipliers[i] = 1.0f;
            for (s32 i = 0; i < NumIngredientsMax; ++i)
                mIngredientNumSuccessRates[i] = i * 5;

            bufferedStringCopyFromCStrAndHash(mFairyTonicName, mFairyTonicNameHash,
                                              rodataStr<0x101ea494u>("Item_Cook_C_16"));
            bufferedStringCopyFromCStrAndHash(mFailActorName, mFailActorNameHash,
                                              rodataStr<0x101ea4a4u>("Item_Cook_O_01"));
            bufferedStringCopyFromCStrAndHash(mMonsterExtractName, mMonsterExtractNameHash,
                                              rodataStr<0x101ea4b4u>("Item_Material_08"));

            mLifeRecoverMultiplier = 1.0f;
            mFailActorLifeRecoverMultiplier = 1.0f;
            mFailActorLifeRecover = 4;
            mStoneFoodActorLifeRecover = 1;
            mCritEffectTime = 300;

            botw::GuestLocal<al::ByamlIter> sys_iter;
            botw::GuestLocal<al::ByamlIter> arr_iter;
            botw::GuestLocal<al::ByamlIter> elem_iter;
            botw::abi::call<void>(kByamlIterCtor, sys_iter.ptr());
            botw::abi::call<void>(kByamlIterCtor, arr_iter.ptr());
            botw::abi::call<void>(kByamlIterCtor, elem_iter.ptr());

            if (botw::abi::call<bool>(kByamlTryGetIterByKey, static_cast<al::ByamlIter*>(mConfig),
                                      sys_iter.ptr(), rodataStr<0x101ea438u>("System"))) {
                botw::GuestLocal<gptr<const char>> str_val{nullptr};
                if (sys_iter->tryGetStringByKey(reinterpret_cast<const char**>(str_val.ptr()),
                                                rodataStr<0x101ea440u>("FA"))) {
                    bufferedStringCopyFromCStrAndHash(mFailActorName, mFailActorNameHash,
                                                      static_cast<const char*>(*str_val));
                }
                if (sys_iter->tryGetStringByKey(reinterpret_cast<const char**>(str_val.ptr()),
                                                rodataStr<0x101ea40cu>("FCA"))) {
                    bufferedStringCopyFromCStrAndHash(mFairyTonicName, mFairyTonicNameHash,
                                                      static_cast<const char*>(*str_val));
                }
                if (sys_iter->tryGetStringByKey(reinterpret_cast<const char**>(str_val.ptr()),
                                                rodataStr<0x101ea410u>("MEA"))) {
                    bufferedStringCopyFromCStrAndHash(mMonsterExtractName, mMonsterExtractNameHash,
                                                      static_cast<const char*>(*str_val));
                }

                botw::GuestLocal<be<f32>> float_val{0.0f};
                if (botw::abi::call<bool>(kByamlTryGetFloatByKey, sys_iter.ptr(), float_val.ptr(),
                                          rodataStr<0x101ea444u>("LRMR")) &&
                    !(static_cast<f32>(*float_val) < 0.0f)) {
                    mLifeRecoverMultiplier = static_cast<f32>(*float_val);
                }
                if (botw::abi::call<bool>(kByamlTryGetFloatByKey, sys_iter.ptr(), float_val.ptr(),
                                          rodataStr<0x101ea44cu>("FALRMR")) &&
                    !(static_cast<f32>(*float_val) < 0.0f)) {
                    mFailActorLifeRecoverMultiplier = static_cast<f32>(*float_val);
                }

                botw::GuestLocal<be<s32>> int_val{0};
                if (botw::abi::call<bool>(kByamlTryGetIntByKey, sys_iter.ptr(), int_val.ptr(),
                                          rodataStr<0x101ea454u>("FALR")) &&
                    !(static_cast<f32>(static_cast<s32>(*int_val)) < 0.0f)) {
                    mFailActorLifeRecover = static_cast<s32>(*int_val);
                }
                if (botw::abi::call<bool>(kByamlTryGetIntByKey, sys_iter.ptr(), int_val.ptr(),
                                          rodataStr<0x101ea41cu>("SFALR")) &&
                    !(static_cast<f32>(static_cast<s32>(*int_val)) < 0.0f)) {
                    mStoneFoodActorLifeRecover = static_cast<s32>(*int_val);
                }
                if (botw::abi::call<bool>(kByamlTryGetIntByKey, sys_iter.ptr(), int_val.ptr(),
                                          rodataStr<0x101ea424u>("SSAET")) &&
                    !(static_cast<f32>(static_cast<s32>(*int_val)) < 0.0f)) {
                    mCritEffectTime = static_cast<s32>(*int_val);
                }

                if (botw::abi::call<bool>(kByamlTryGetIterByKey, sys_iter.ptr(), arr_iter.ptr(),
                                          rodataStr<0x101ea414u>("CEI"))) {
                    const s32 count = arr_iter->getSize();
                    for (s32 i = 0; i < count; ++i) {
                        if (!botw::abi::call<bool>(kByamlTryGetIterByIndex, arr_iter.ptr(),
                                                   elem_iter.ptr(), i)) {
                            continue;
                        }
                        botw::GuestLocal<be<u32>> type_hash{0u};
                        if (!botw::abi::call<bool>(kByamlTryGetUIntByKey, elem_iter.ptr(),
                                                   type_hash.ptr(), rodataStr<0x101ea42cu>("T"))) {
                            continue;
                        }
                        const CookEffectId id = getCookEffectId(static_cast<u32>(*type_hash));
                        if (id == CookEffectId::None)
                            continue;
                        const u32 idx = static_cast<u32>(id) < static_cast<u32>(NumEffectSlots)
                                            ? static_cast<u32>(id)
                                            : 0u;
                        CookingEffectEntry& effect_entry = mCookingEffectEntries[idx];
                        if (botw::abi::call<bool>(kByamlTryGetIntByKey, elem_iter.ptr(),
                                                  int_val.ptr(), rodataStr<0x101ea45cu>("BT"))) {
                            effect_entry.boost_time = static_cast<s32>(*int_val);
                        }
                        if (botw::abi::call<bool>(kByamlTryGetIntByKey, elem_iter.ptr(),
                                                  int_val.ptr(), rodataStr<0x101ea45fu>("Ma"))) {
                            effect_entry.max = static_cast<s32>(*int_val);
                        }
                        if (botw::abi::call<bool>(kByamlTryGetIntByKey, elem_iter.ptr(),
                                                  int_val.ptr(), rodataStr<0x101ea462u>("Mi"))) {
                            effect_entry.min = static_cast<s32>(*int_val);
                        }
                        if (botw::abi::call<bool>(kByamlTryGetFloatByKey, elem_iter.ptr(),
                                                  float_val.ptr(), rodataStr<0x101ea465u>("MR"))) {
                            effect_entry.multiplier = static_cast<f32>(*float_val);
                        }
                        if (botw::abi::call<bool>(kByamlTryGetIntByKey, elem_iter.ptr(),
                                                  int_val.ptr(), rodataStr<0x101ea418u>("SSA"))) {
                            effect_entry.super_success_amount = static_cast<s32>(*int_val);
                        }
                    }
                }

                if (botw::abi::call<bool>(kByamlTryGetIterByKey, sys_iter.ptr(), arr_iter.ptr(),
                                          rodataStr<0x101ea468u>("NMMR"))) {
                    const s32 count = arr_iter->getSize();
                    for (s32 i = 0; i < count; ++i) {
                        if (!botw::abi::call<bool>(kByamlTryGetFloatByIndex, arr_iter.ptr(),
                                                   float_val.ptr(), i)) {
                            continue;
                        }
                        if (i >= NumIngredientsMax)
                            continue;
                        f32 v = static_cast<f32>(*float_val);
                        if (v < 0.0f)
                            v = 0.0f;
                        else if (v > 5.0f)
                            v = 5.0f;
                        mIngredientNumMultipliers[i] = v;
                    }
                }

                if (botw::abi::call<bool>(kByamlTryGetIterByKey, sys_iter.ptr(), arr_iter.ptr(),
                                          rodataStr<0x101ea430u>("NMSSR"))) {
                    const s32 count = arr_iter->getSize();
                    for (s32 i = 0; i < count; ++i) {
                        if (!botw::abi::call<bool>(kByamlTryGetIntByIndex, arr_iter.ptr(),
                                                   int_val.ptr(), i)) {
                            continue;
                        }
                        if (i >= NumIngredientsMax)
                            continue;
                        s32 v = static_cast<s32>(*int_val);
                        if (v < -100)
                            v = -100;
                        else if (v > 100)
                            v = 100;
                        mIngredientNumSuccessRates[i] = v;
                    }
                }
            }
        }
    }

    botw::abi::call<void>(kLoadArgDtor, load_arg.ptr(), 0);
#else
    (void)heap;
#endif
}

void CookingMgr::cookCalcSpiceBoost(const IngredientArray& ingredients, CookItem& cook_item) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<be<s32>> int_val{0};
    void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);

    for (s32 i = 0; i < NumIngredientsMax; ++i) {
        const u32 idx =
            static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax) ? static_cast<u32>(i) : 0u;
        const Ingredient& ing = ingredients.mBuffer[idx];
        if (!static_cast<const void*>(ing.arg))
            continue;
        if (botw::abi::call<bool>(kInfoDataHasTagByIter, info, &ing.actor_data, kTagCookEnemy))
            continue;
        if (!botw::abi::call<bool>(kInfoDataHasTagByIter, info, &ing.actor_data, kTagCookSpice))
            continue;

        if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                  rodataStr<0x101ea5b8u>("cookSpiceBoostHitPointRecover")) &&
            static_cast<s32>(*int_val) > 0) {
            cook_item.life_recover = static_cast<f32>(cook_item.life_recover) +
                                     static_cast<f32>(static_cast<s32>(*int_val));
        }
        if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ing.actor_data, int_val.ptr(),
                                  rodataStr<0x101ea580u>("cookSpiceBoostEffectiveTime")) &&
            static_cast<s32>(*int_val) > 0) {
            cook_item.effect_time =
                static_cast<s32>(cook_item.effect_time) + static_cast<s32>(*int_val);
        }
        // Wii U v208 reuses the outer loop index `i` in the heart/stamina inner loops (running
        // only when `i == 0` and advancing `i` to `1`).
        const u32 heart_idx =
            static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax) ? static_cast<u32>(i) : 0u;
        if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ingredients.mBuffer[heart_idx].actor_data,
                                  int_val.ptr(),
                                  rodataStr<0x101ea59cu>("cookSpiceBoostMaxHeartLevel")) &&
            static_cast<s32>(*int_val) > 0) {
            const f32 boost = static_cast<f32>(static_cast<s32>(*int_val));
            if (static_cast<CookEffectId>(cook_item.effect_id) == CookEffectId::LifeMaxUp) {
                for (; i < 1; ++i)
                    cook_item.vitality_boost = static_cast<f32>(cook_item.vitality_boost) + boost;
            } else {
                for (; i < 1; ++i) {
                }
            }
        }
        const u32 stam_idx =
            static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax) ? static_cast<u32>(i) : 0u;
        if (botw::abi::call<bool>(kByamlTryGetIntByKey, &ingredients.mBuffer[stam_idx].actor_data,
                                  int_val.ptr(),
                                  rodataStr<0x101ea5d8u>("cookSpiceBoostStaminaLevel")) &&
            static_cast<s32>(*int_val) > 0) {
            const f32 boost = static_cast<f32>(static_cast<s32>(*int_val));
            if (static_cast<CookEffectId>(cook_item.effect_id) == CookEffectId::GutsRecover) {
                for (; i < 1; ++i)
                    cook_item.vitality_boost = static_cast<f32>(cook_item.vitality_boost) + boost;
            } else {
                for (; i < 1; ++i) {
                    if (static_cast<CookEffectId>(cook_item.effect_id) == CookEffectId::ExGutsMaxUp)
                        cook_item.vitality_boost =
                            static_cast<f32>(cook_item.vitality_boost) + boost;
                }
            }
        }
    }
#else
    (void)ingredients;
    (void)cook_item;
#endif
}

bool CookingMgr::cook(const CookArg& arg, CookItem& out, const BoostArg* boost_arg) {
#if BOTW_GUEST_LAYOUT
    void* info = *botw::guest_to_host<gptr<void>>(kInfoDataInstance);
    botw::GuestLocal<al::ByamlIter> recipes_iter;
    botw::abi::call<void>(kByamlIterCtor, recipes_iter.ptr());

    botw::GuestLocal<IngredientArray> ingredients;
    botw::abi::call<void>(kConstructArray, ingredients->mBuffer,
                          static_cast<u32>(NumIngredientsMax), static_cast<u32>(sizeof(Ingredient)),
                          kIngredientCtor);

    if (!static_cast<const void*>(mConfig) || !info) {
        botw::abi::call<void>(kCookItemReset, this, &out);
        return false;
    }

    s32 num_ingredients = 0;
    for (s32 i = 0; i < NumIngredientsMax; ++i) {
        const u32 arg_idx =
            static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax) ? static_cast<u32>(i) : 0u;
        const CookIngredient& src = arg.ingredients[arg_idx];
        if (safeStringIsEmpty(src.name))
            continue;
        src.name.callAssureTermination();
        const u32 hash = botw::abi::call<u32>(kHashCrc32CalcStringHash, src.name.cstr());
        const u32 dst_idx = static_cast<u32>(num_ingredients) < static_cast<u32>(NumIngredientsMax)
                                ? static_cast<u32>(num_ingredients)
                                : 0u;
        if (!botw::abi::call<bool>(kInfoDataTryGetIterByHash, info,
                                   &ingredients->mBuffer[dst_idx].actor_data, hash, 1)) {
            continue;
        }
        ingredients->mBuffer[dst_idx].name_hash = hash;
        ingredients->mBuffer[dst_idx].arg = &arg.ingredients[arg_idx];
        ++num_ingredients;
    }

    if (num_ingredients == 0) {
        botw::abi::call<void>(kCookItemReset, this, &out);
        return false;
    }

    const char* name_key = rodataStr<0x101ea65cu>("name");
    const char* result_key = rodataStr<0x101ea63cu>("Result");
    const char* recipe_key = rodataStr<0x101ea644u>("Recipe");
    const char* actors_key = rodataStr<0x101ea64cu>("Actors");
    const char* tags_key = rodataStr<0x101ea654u>("Tags");

    auto finish_recipe = [&](const al::ByamlIter& recipe_iter, const al::ByamlIter& result_iter,
                             botw::GuestLocal<gptr<const char>>& result_str) {
        result_iter.tryGetStringByKey(reinterpret_cast<const char**>(result_str.ptr()), name_key);
        botw::GuestLocal<sead::SafeString> ss_name(static_cast<const char*>(*result_str));
        bufferedStringCopyWithMemMove(out.actor_name, *ss_name);
        botw::abi::call<void>(kCookCalcIngredientsBoost, this, ingredients.ptr(), &out);
        if (botw::abi::call<bool>(kIsCookFailure, this, &out)) {
            botw::abi::call<void>(kCookFail, this, &out);
            return true;
        }
        botw::abi::call<void>(kCookCalcCritBoost, this, ingredients.ptr(), &out, boost_arg);
        botw::abi::call<void>(kCookCalcSpiceBoost, this, ingredients.ptr(), &out);
        botw::abi::call<void>(kCookCalcRecipeBoost, this, &recipe_iter, &out);
        botw::abi::call<void>(kCookAdjustItem, this, &out);
        botw::abi::call<void>(kCookCalcItemPrice, this, ingredients.ptr(), &out);
        return true;
    };

    if (num_ingredients > 1 &&
        botw::abi::call<bool>(kByamlTryGetIterByKey, static_cast<al::ByamlIter*>(mConfig),
                              recipes_iter.ptr(), rodataStr<0x101ea630u>("Recipes"))) {
        const s32 num_recipes = recipes_iter->getSize();
        botw::GuestLocal<gptr<const char>> result_str{nullptr};
        botw::GuestLocal<be<u32>> result_hash{0u};
        botw::GuestLocal<al::ByamlIter> recipe_iter;
        botw::GuestLocal<al::ByamlIter> group_iter;
        botw::GuestLocal<al::ByamlIter> actors_iter;
        botw::GuestLocal<al::ByamlIter> tags_iter;
        botw::abi::call<void>(kByamlIterCtor, recipe_iter.ptr());
        botw::abi::call<void>(kByamlIterCtor, group_iter.ptr());
        botw::abi::call<void>(kByamlIterCtor, actors_iter.ptr());
        botw::abi::call<void>(kByamlIterCtor, tags_iter.ptr());

        for (s32 r = 0; r < num_recipes; ++r) {
            if (!botw::abi::call<bool>(kByamlTryGetIterByIndex, recipes_iter.ptr(),
                                       recipe_iter.ptr(), r)) {
                continue;
            }
            recipe_iter->tryGetStringByKey(reinterpret_cast<const char**>(result_str.ptr()),
                                           result_key);
            botw::abi::call<bool>(kByamlTryGetUIntByKey, recipe_iter.ptr(), result_hash.ptr(),
                                  recipe_key);
            s32 num_actors = 0;
            if (botw::abi::call<bool>(kByamlTryGetIterByKey, recipe_iter.ptr(), actors_iter.ptr(),
                                      actors_key)) {
                num_actors = actors_iter->getSize();
            }
            s32 num_tags = 0;
            if (botw::abi::call<bool>(kByamlTryGetIterByKey, recipe_iter.ptr(), tags_iter.ptr(),
                                      tags_key)) {
                num_tags = tags_iter->getSize();
            }
            if (num_actors + num_tags > num_ingredients || (num_actors | num_tags) == 0)
                continue;

            for (s32 k = 0; k < NumIngredientsMax; ++k)
                ingredients->mBuffer[k].used_in_recipe = false;

            bool matched = true;
            for (s32 a = 0; a < num_actors && matched; ++a) {
                if (!botw::abi::call<bool>(kByamlTryGetIterByIndex, actors_iter.ptr(),
                                           group_iter.ptr(), a)) {
                    continue;
                }
                const s32 gsize = group_iter->getSize();
                s32 g = 0;
                for (; g < gsize; ++g) {
                    botw::GuestLocal<be<u32>> h{0u};
                    botw::abi::call<bool>(kByamlTryGetUIntByIndex, group_iter.ptr(), h.ptr(), g);
                    if (botw::abi::call<bool>(kFindIngredientByName, this, ingredients.ptr(),
                                              static_cast<u32>(*h), num_ingredients)) {
                        break;
                    }
                }
                if (g == gsize)
                    matched = false;
            }
            for (s32 t = 0; t < num_tags && matched; ++t) {
                if (!botw::abi::call<bool>(kByamlTryGetIterByIndex, tags_iter.ptr(),
                                           group_iter.ptr(), t)) {
                    continue;
                }
                const s32 gsize = group_iter->getSize();
                s32 g = 0;
                for (; g < gsize; ++g) {
                    botw::GuestLocal<be<u32>> h{0u};
                    botw::abi::call<bool>(kByamlTryGetUIntByIndex, group_iter.ptr(), h.ptr(), g);
                    if (botw::abi::call<bool>(kFindIngredientByTag, this, ingredients.ptr(),
                                              static_cast<u32>(*h), num_ingredients)) {
                        break;
                    }
                }
                if (g == gsize)
                    matched = false;
            }
            if (!matched)
                continue;

            botw::GuestLocal<al::ByamlIter> result_iter;
            botw::abi::call<void>(kByamlIterCtor, result_iter.ptr());
            if (botw::abi::call<bool>(kInfoDataTryGetIterByHash, info, result_iter.ptr(),
                                      static_cast<u32>(*result_hash), 1)) {
                return finish_recipe(*recipe_iter, *result_iter, result_str);
            }
        }
    }

    const Ingredient* single_ing = nullptr;
    if (num_ingredients == 1) {
        single_ing = &ingredients->mBuffer[0];
    } else {
        for (s32 i = 0; i < num_ingredients; ++i) {
            const u32 idx = static_cast<u32>(i) < static_cast<u32>(NumIngredientsMax)
                                ? static_cast<u32>(i)
                                : 0u;
            if (botw::abi::call<bool>(kInfoDataHasTagByIter, info,
                                      &ingredients->mBuffer[idx].actor_data, kTagCookSpice)) {
                continue;
            }
            if (single_ing) {
                single_ing = nullptr;
                break;
            }
            single_ing = &ingredients->mBuffer[idx];
        }
    }

    if (single_ing &&
        botw::abi::call<bool>(kByamlTryGetIterByKey, static_cast<al::ByamlIter*>(mConfig),
                              recipes_iter.ptr(), rodataStr<0x101ea664u>("SingleRecipes"))) {
        const s32 num_recipes = recipes_iter->getSize();
        botw::GuestLocal<gptr<const char>> result_str{nullptr};
        botw::GuestLocal<be<u32>> result_hash{0u};
        botw::GuestLocal<be<s32>> min_num{0};
        botw::GuestLocal<al::ByamlIter> recipe_iter;
        botw::GuestLocal<al::ByamlIter> actors_iter;
        botw::GuestLocal<al::ByamlIter> tags_iter;
        botw::abi::call<void>(kByamlIterCtor, recipe_iter.ptr());
        botw::abi::call<void>(kByamlIterCtor, actors_iter.ptr());
        botw::abi::call<void>(kByamlIterCtor, tags_iter.ptr());

        for (s32 r = 0; r < num_recipes; ++r) {
            if (!botw::abi::call<bool>(kByamlTryGetIterByIndex, recipes_iter.ptr(),
                                       recipe_iter.ptr(), r)) {
                continue;
            }
            recipe_iter->tryGetStringByKey(reinterpret_cast<const char**>(result_str.ptr()),
                                           result_key);
            botw::abi::call<bool>(kByamlTryGetUIntByKey, recipe_iter.ptr(), result_hash.ptr(),
                                  recipe_key);
            if (!botw::abi::call<bool>(kByamlTryGetIntByKey, recipe_iter.ptr(), min_num.ptr(),
                                       rodataStr<0x101ea638u>("Num"))) {
                continue;
            }
            if (num_ingredients < static_cast<s32>(*min_num))
                continue;

            s32 num_actors = 0;
            if (botw::abi::call<bool>(kByamlTryGetIterByKey, recipe_iter.ptr(), actors_iter.ptr(),
                                      actors_key)) {
                num_actors = actors_iter->getSize();
            }
            s32 num_tags = 0;
            if (botw::abi::call<bool>(kByamlTryGetIterByKey, recipe_iter.ptr(), tags_iter.ptr(),
                                      tags_key)) {
                num_tags = tags_iter->getSize();
            }

            bool matched = false;
            for (s32 a = 0; a < num_actors; ++a) {
                botw::GuestLocal<be<u32>> h{0u};
                if (botw::abi::call<bool>(kByamlTryGetUIntByIndex, actors_iter.ptr(), h.ptr(), a) &&
                    static_cast<u32>(single_ing->name_hash) == static_cast<u32>(*h)) {
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                for (s32 t = 0; t < num_tags; ++t) {
                    botw::GuestLocal<be<u32>> h{0u};
                    if (botw::abi::call<bool>(kByamlTryGetUIntByIndex, tags_iter.ptr(), h.ptr(),
                                              t) &&
                        botw::abi::call<bool>(kInfoDataHasTagByIter, info, &single_ing->actor_data,
                                              static_cast<u32>(*h))) {
                        matched = true;
                        break;
                    }
                }
            }
            if (!matched)
                continue;

            botw::GuestLocal<al::ByamlIter> result_iter;
            botw::abi::call<void>(kByamlIterCtor, result_iter.ptr());
            if (botw::abi::call<bool>(kInfoDataTryGetIterByHash, info, result_iter.ptr(),
                                      static_cast<u32>(*result_hash), 1)) {
                return finish_recipe(*recipe_iter, *result_iter, result_str);
            }
        }
    }

    bufferedStringCopyWithMemMove(out.actor_name, mFailActorName);
    botw::abi::call<void>(kCookCalcIngredientsBoost, this, ingredients.ptr(), &out);
    botw::abi::call<void>(kCookFail, this, &out);
    return true;
#else
    (void)arg;
    (void)out;
    (void)boost_arg;
    return false;
#endif
}

BOTW_EXPORT(0x02db61d8, &CookingMgr::getCookEffectId);
BOTW_EXPORT(0x02db62fc, &CookingMgr::init);
BOTW_EXPORT(0x02db7568, &CookingMgr::isMedicine);
BOTW_EXPORT(0x02db75ec, &CookingMgr::getCookEffectIdFromTreeMap);
BOTW_EXPORT(0x02db7634, &CookingMgr::getCookEffectIdByName);
BOTW_EXPORT(0x02db7690, &CookingMgr::isCookFailure);
BOTW_EXPORT(0x02db7fa4, &CookingMgr::cookFail);
BOTW_EXPORT(0x02db8354, &CookingMgr::cookHandleMonsterExtract);
BOTW_EXPORT(0x02db85ac, &CookingMgr::cookHandleCrit);
BOTW_EXPORT(0x02db88bc, &CookingMgr::cookCalcCritBoost);
BOTW_EXPORT(0x02db8a44, &CookingMgr::cookCalcSpiceBoost);
BOTW_EXPORT(0x02db8df4, &CookingMgr::cookCalcRecipeBoost);
BOTW_EXPORT(0x02db8eac, &CookingMgr::cookAdjustItem);
BOTW_EXPORT(0x02db94ec, &CookingMgr::cook);
BOTW_EXPORT(0x02db90c8, &CookingMgr::cookCalcItemPrice);
BOTW_EXPORT(0x02db9f78, &CookItem::reset);

} // namespace uking
