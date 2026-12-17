#pragma once

#include "SmSdk/mygui_include.hpp"
#include "SmSdk/Gui/GuiBase.hpp"

SMSDK_BEGIN_NAMESPACE

struct InventoryGui : public GuiBase
{
	/* 0x0070 */ SDK_PRI char pad_0x70[0x7F0];
	/* 0x0860 */ SDK_PUB MyGUI::IntCoord m_pos;
	/* 0x0870 */ SDK_PRI char pad_0x7D8[0x20];
}; // Size: 0x890

static_assert(sizeof(InventoryGui) == 0x890, "InventoryGui: Incorrect Size");

SMSDK_END_NAMESPACE