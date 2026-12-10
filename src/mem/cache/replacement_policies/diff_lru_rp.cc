#include "mem/cache/replacement_policies/diff_lru_rp.hh"

#include <cassert>
#include <memory>

#include "params/DiffLRURP.hh"
#include "sim/cur_tick.hh"

namespace gem5
{

GEM5_DEPRECATED_NAMESPACE(ReplacementPolicy, replacement_policy);
namespace replacement_policy
{

DiffLRU::DiffLRU(const Params &p)
  : Base(p)
{
}

void
DiffLRU::invalidate(
    const std::shared_ptr<ReplacementData>& replacement_data)
{
    auto data = std::static_pointer_cast<DiffLRUReplData>(replacement_data);
    data->lastTouchTick = Tick(0);
    data->reused = false;
}

void
DiffLRU::touch(
    const std::shared_ptr<ReplacementData>& replacement_data) const
{
    auto data = std::static_pointer_cast<DiffLRUReplData>(replacement_data);
    data->lastTouchTick = curTick();
    data->reused = true;
}

void
DiffLRU::reset(
    const std::shared_ptr<ReplacementData>& replacement_data) const
{
    auto data = std::static_pointer_cast<DiffLRUReplData>(replacement_data);
    data->lastTouchTick = curTick();
    data->reused = false;
}

ReplaceableEntry*
DiffLRU::getVictim(const ReplacementCandidates& candidates) const
{
    assert(!candidates.empty());

    ReplaceableEntry* reused_victim = nullptr;
    ReplaceableEntry* unreused_victim = nullptr;

    for (const auto& candidate : candidates) {
        auto data = std::static_pointer_cast<DiffLRUReplData>(
            candidate->replacementData);
        ReplaceableEntry*& victim =
            data->reused ? reused_victim : unreused_victim;
        if (victim == nullptr) {
            victim = candidate;
            continue;
        }
        auto victim_data = std::static_pointer_cast<DiffLRUReplData>(
            victim->replacementData);
        if (data->lastTouchTick < victim_data->lastTouchTick) {
            victim = candidate;
        }
    }

    ReplaceableEntry* victim =
        unreused_victim != nullptr ? unreused_victim : reused_victim;

    if (reused_victim != nullptr && unreused_victim != nullptr) {
        auto victim_data = std::static_pointer_cast<DiffLRUReplData>(
            victim->replacementData);
        for (const auto& candidate : candidates) {
            auto data = std::static_pointer_cast<DiffLRUReplData>(
                candidate->replacementData);
            if (data->lastTouchTick > victim_data->lastTouchTick) {
                data->reused = false;
            }
        }
    }

    return victim;
}

std::shared_ptr<ReplacementData>
DiffLRU::instantiateEntry()
{
    return std::shared_ptr<ReplacementData>(new DiffLRUReplData());
}

}
}
