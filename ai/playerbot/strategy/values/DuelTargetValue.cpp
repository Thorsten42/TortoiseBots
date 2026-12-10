
#include "playerbot/playerbot.h"
#include "DuelTargetValue.h"

using namespace ai;

Unit* DuelTargetValue::Calculate()
{
    if (!bot->m_duel || TbGuidOf(bot->m_duel->opponent).IsEmpty()) return nullptr;
    return ObjectAccessor::GetUnit(*bot, TbGuidOf(bot->m_duel->opponent));
}
