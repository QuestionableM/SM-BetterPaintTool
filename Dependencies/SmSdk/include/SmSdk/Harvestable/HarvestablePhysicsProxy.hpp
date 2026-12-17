#pragma once

#include "SmSdk/Physics/PhysicsProxy.hpp"
#include "SmSdk/config.hpp"

SMSDK_BEGIN_NAMESPACE

class HarvestablePhysicsProxy : public PhysicsProxy
{
	/* 0x0030 */ SDK_PRI char pad_0x30[0x10];
	/* 0x0040 */ SDK_PUB std::int32_t m_iHarvestableId;
};

static_assert(offsetof(HarvestablePhysicsProxy, HarvestablePhysicsProxy::m_iHarvestableId) == 0x40, "HarvestablePhysicsProxy::m_iHarvestableId: Incorrect offset");

SMSDK_END_NAMESPACE