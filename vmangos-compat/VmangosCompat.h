// VMaNGOS core compatibility, included at the end of ai/cmangos-compat-shim.h
// when TortoiseBots.cmake detects a VMaNGOS core (TORTOISEBOTS_CORE_VMANGOS).
// Everything here maps a Tortoise core name onto the VMaNGOS one; nothing
// changes behaviour.
#pragma once

#include <optional>
#include <string_view>
#include <filesystem>
#include "Util.h"
#include "Utilities/Random.h"
#include "TradeData.h"
#include "SpellMgr.h"
#include "DBCStores.h"
#include "Guild.h"
#include "GuildBank.h"
#include "GridNotifiers.h"
#include "MoveSpline.h"
#include "Server/Packet.h"
#include "Server/WorldSession.h"

// --- Area flags: Tortoise keeps the old cmangos names, VMaNGOS names them
// after what the client does with them (same bits).
#define AREA_FLAG_SLAVE_CAPITAL AREA_FLAG_ALLOW_TRADE_CHANNEL
#define AREA_FLAG_CAPITAL AREA_FLAG_LINKED_CHAT
#define AREA_FLAG_CITY AREA_FLAG_LINKED_CHAT_SPECIAL_AREA

// --- Unit states VMaNGOS has only under the UNIT_STATE_ spelling.
#define UNIT_STAT_CAN_NOT_REACT_OR_LOST_CONTROL UNIT_STATE_CAN_NOT_REACT_OR_LOST_CONTROL
#define UNIT_STAT_CHASE UNIT_STATE_CHASE
#define UNIT_STAT_NO_FREE_MOVE UNIT_STATE_NO_FREE_MOVE

// --- Item spell trigger 5 (no equip cooldown) is not in VMaNGOS's enum.
#define ITEM_SPELLTRIGGER_ON_NO_DELAY_USE ItemSpelltriggerType(5)

// --- Constants VMaNGOS names after what the client does with the bit.
#define AREA_FLAG_DUEL AREA_FLAG_ALLOW_DUELING
#define SPELL_ATTR_CASTABLE_WHILE_MOUNTED SPELL_ATTR_ALLOW_WHILE_MOUNTED
#define SPELL_ATTR_TRADESPELL SPELL_ATTR_IS_TRADESKILL
#define SPELL_ATTR_RANGED SPELL_ATTR_USES_RANGED_SLOT
#define SPELL_ATTR_OUTDOORS_ONLY SPELL_ATTR_ONLY_OUTDOORS
#define SPELL_ATTR_EX_DISPEL_AURAS_ON_IMMUNITY SPELL_ATTR_EX_IMMUNITY_PURGES_EFFECT
#define SPELL_ATTR_EX2_TAME_BEAST SPELL_ATTR_EX2_NO_ACTIVE_PETS
#define SPELL_ATTR_EX2_IGNORE_LOS SPELL_ATTR_EX2_IGNORE_LINE_OF_SIGHT
#define TARGET_FLAG_UNK1 TARGET_FLAG_LOCKED
#define SPELL_INTERRUPT_FLAG_INTERRUPT SPELL_INTERRUPT_FLAG_STUN
#define PLAYER_FIELD_LIFETIME_HONORABLE_KILLS PLAYER_FIELD_LIFETIME_HONORBALE_KILLS
// Bits VMaNGOS has no name for.
#define PLAYER_FLAGS_SANCTUARY 0x00010000
#define AURA_INTERRUPT_FLAG_NOT_SEATED 0x00040000
#define UNIT_NPC_FLAG_OUTDOORPVP NPCFlags(0x20000000)
#define PLAYER_EXTRA_GM_DISABLE_SOCIAL 0 // Tortoise GM social hiding, not in VMaNGOS

// --- Tortoise-only gossip option (the Turtle guild banker).
#define GOSSIP_OPTION_GUILD_BANKER 18

// --- Shared helpers Tortoise has and VMaNGOS does not.
#define DEBUG_LOG(...) sLog.outDebug(__VA_ARGS__)
template<class T, size_t N> constexpr size_t countof(T const (&)[N]) { return N; }
#define Buff_Entries g_buffEntries
inline SkillRaceClassInfoEntry const* GetSkillRaceClassInfo(uint32 skill, uint8 race, uint8 class_)
{
    return sSpellMgr.GetSkillRaceClassInfo(skill, race, class_);
}
inline char const* GetClassName(uint8 class_, uint8 locale) { return GetUnitClassName(class_, locale); }
namespace MaNGOS
{
    class AllCreaturesInRange
    {
    public:
        AllCreaturesInRange(WorldObject const* pObject, float fMaxRange) : m_pObject(pObject), m_fRange(fMaxRange) {}
        bool operator() (Unit* pUnit) { return m_pObject->IsWithinDist(pUnit, m_fRange, false); }
    private:
        WorldObject const* m_pObject;
        float m_fRange;
    };
}

// --- Raid-binding creatures: Tortoise flags_extra INSTANCE_BIND, VMaNGOS
// the static flag that locks the tappers to the raid.
inline bool TbTemplateBindsInstance(CreatureInfo const* info)
{
    return info && (info->static_flags2 & CREATURE_STATIC_FLAG_2_LOCK_TAPPERS_TO_RAID_ON_DEATH);
}

// --- Turtle's content phase is VMaNGOS's patch (as the world DB converter
// maps it: phase 2 = 1.9, 3 = 1.11, 4 = 1.12).
inline uint32 TbContentPhase()
{
    uint8 const patch = sWorld.GetWowPatch();
    return patch >= WOW_PATCH_112 ? 4 : patch >= WOW_PATCH_111 ? 3 : patch >= WOW_PATCH_109 ? 2 : 1;
}

// --- Quest sharing: Tortoise's divider guid is VMaNGOS's quest share info.
inline ObjectGuid TbDividerGuid(Player const* player)
{
    auto const& info = player->GetQuestShareInfo();
    return info ? info->PlayerGuid : ObjectGuid();
}
inline void TbClearDivider(Player* player) { player->ClearQuestShareInfo(); }

// --- ObjectMgr::IsConditionSatisfied is a free function in VMaNGOS.
#define TB_IS_CONDITION_SATISFIED ::IsConditionSatisfied

// --- Area trigger scripts: VMaNGOS keeps the script on the trigger itself.
inline bool TbAreaTriggerHasScript(uint32 triggerId)
{
    AreaTriggerEntry const* at = sObjectMgr.GetAreaTrigger(triggerId);
    return at && at->script_name != 0;
}

// --- Unit::IsTargetable(forAttack, isAttackerPlayer) without an attacker.
#define IsTargetable(forAttack, isAttackerPlayer) IsTargetableBy(nullptr, false, true, !(forAttack))

// --- Renamed core members.
#define GetAverageDiff GetCurrentDiff
#define watching_cinematic_entry GetCurrentCinematicEntry()
#define RemoveAllSpellCooldown RemoveAllCooldowns
#define SendPlaySpellVisual SendPlaySpellVisualKit
#define isVisibleFor(player, viewPoint) IsVisibleForInState(player, viewPoint, false)
#define _Bank GetBank(false)
#define getQuestStatusMap GetQuestStatusMap
#define getPetType GetPetType
#define isLogingOut IsLogingOut
#define isTameable IsTameable
#define unlearnSpell UnlearnSpell
#define beast_family pet_family
#define m_InstanceValid m_instanceValid
#define item_template itemId
#define item_guid itemGuid
#define GetGameObjectInfo GetGameObjectTemplate
#define AddSpellAndCategoryCooldowns(spellInfo, itemId) AddCooldown(spellInfo, sObjectMgr.GetItemPrototype(itemId))

// --- Session handlers: VMaNGOS handlers take typed packets
// (WorldPackets::...), the module builds raw WorldPackets. TbClientPacket
// reads the raw packet into the typed one for the duration of the call.
template<class P>
class TbClientPacket
{
public:
    TbClientPacket() = default; // handlers called without a packet
    explicit TbClientPacket(WorldPacket& raw) { m_packet.ReadFromWorldPacket(raw); }
    explicit TbClientPacket(WorldPacket const& raw) { WorldPacket copy(raw); m_packet.ReadFromWorldPacket(copy); }
    P const& get() const { return m_packet; }
private:
    P m_packet;
};
#include "VmangosSessionHandlers.h"

// --- Talking distance. VMaNGOS measures it as the client does, from centre to
// centre. INTERACTION_DISTANCE goes from edge to edge and reaches farther: a bot
// that trusts it stands still where the NPC does not answer yet.
inline bool TbInTalkReach(Player const* bot, WorldObject const* npc)
{
    return npc->IsWithinDistInMap(bot, TALK_DISTANCE, true, SizeFactor::None);
}

// --- Accepting a trade. The accept names the state of the partner's offer it
// was given for, and VMaNGOS turns an accept for an older offer down. The bots
// decide on the live TradeData, so theirs is always for the current offer.
inline void TbAcceptTrade(Player* bot)
{
    TradeData const* mine = bot->GetTradeData();
    TradeData const* theirs = mine ? mine->GetTraderData() : nullptr;
    if (!theirs)
        return;
    WorldPacket accept(CMSG_ACCEPT_TRADE, 4);
    accept << uint32(theirs->GetServerStateIndex());
    bot->GetSession()->HandleAcceptTradeOpcode(accept);
}

// --- Channel chat. VMaNGOS channels belong to the world update (channel
// packets have their own processing stage) and have no locks, so a bot
// does what a client does: it sends join and chat packets through its
// session, from whatever thread it runs on.
inline bool TbSayInChannelAsClient(Player* player, std::string const& channel, std::string const& text)
{
    WorldSession* session = player ? player->GetSession() : nullptr;
    if (!session || channel.empty() || text.empty())
        return false;

    WorldPacket* join = new WorldPacket(CMSG_JOIN_CHANNEL, channel.size() + 2);
    *join << channel << std::string();
    session->QueuePacket(join);

    WorldPacket* chat = new WorldPacket(CMSG_MESSAGECHAT, 8 + channel.size() + text.size() + 2);
    *chat << uint32(CHAT_MSG_CHANNEL) << uint32(LANG_UNIVERSAL) << channel << text;
    session->QueuePacket(chat);
    return true;
}
