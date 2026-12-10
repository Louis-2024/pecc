#ifndef __MEM_CACHE_REPLACEMENT_POLICIES_DIFF_LRU_RP_HH__
#define __MEM_CACHE_REPLACEMENT_POLICIES_DIFF_LRU_RP_HH__

#include "base/types.hh"
#include "mem/cache/replacement_policies/base.hh"

namespace gem5
{

struct DiffLRURPParams;

GEM5_DEPRECATED_NAMESPACE(ReplacementPolicy, replacement_policy);
namespace replacement_policy
{

class DiffLRU : public Base
{
  protected:
    struct DiffLRUReplData : ReplacementData
    {
        Tick lastTouchTick;
        bool reused;

        DiffLRUReplData() : lastTouchTick(0), reused(false) {}
    };

  public:
    typedef DiffLRURPParams Params;
    DiffLRU(const Params &p);
    ~DiffLRU() = default;

    void invalidate(
        const std::shared_ptr<ReplacementData>& replacement_data) override;
    void touch(
        const std::shared_ptr<ReplacementData>& replacement_data) const
        override;
    void reset(
        const std::shared_ptr<ReplacementData>& replacement_data) const
        override;
    ReplaceableEntry* getVictim(
        const ReplacementCandidates& candidates) const override;
    std::shared_ptr<ReplacementData> instantiateEntry() override;
};

}
}

#endif
