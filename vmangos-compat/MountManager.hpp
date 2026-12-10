#pragma once
// Tortoise's MountManager (collection_mount) is CollectionMgr on VMaNGOS.
#include "CollectionMgr.h"
#include <optional>

struct VmangosMountManagerAdapter
{
    std::optional<uint32> GetMountSpellId(uint32 itemId) const
    {
        if (uint32 spellId = sCollectionMgr.GetSpellId(COLLECTION_MOUNT, itemId))
            return spellId;
        return {};
    }
};

inline VmangosMountManagerAdapter sMountMgr;
