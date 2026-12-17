#pragma once

#include "SmSdk/Gui/GuiBase.hpp"

#include <vector>
#include <string>

SMSDK_BEGIN_NAMESPACE

class HudGui2 : public GuiBase
{
	/* 0x0070 */ SDK_PRI char pad_0x70[0xF0];
	/* 0x0160 */ SDK_PUB std::vector<std::vector<std::string>> m_vecInteractionTexts;
	/* 0x0178 */ SDK_PRI char pad_0x178[0x24];
	/* 0x019C */ SDK_PUB float m_fAlertTextTimer;
	/* 0x01A0 */ SDK_PUB std::string m_alertText;
	/* 0x01C0 */ SDK_PRI char pad_0x1C0[0x30];
}; // Size: 0x1F0

static_assert(sizeof(HudGui2) == 0x1F0, "HudGui2: Incorrect Size");

SMSDK_END_NAMESPACE