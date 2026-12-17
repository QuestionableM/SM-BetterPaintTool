#pragma once

#include "SmSdk/mygui_include.hpp"
#include "SmSdk/Gui/GuiBase.hpp"

SMSDK_BEGIN_NAMESPACE

class PaintToolGui : public GuiBase
{
	/* 0x0070 */ SDK_PUB MyGUI::ItemBox* m_pItemBox;
}; // Size: 0x78

static_assert(sizeof(PaintToolGui) == 0x78, "PaintToolGui: Incorrect Size");

SMSDK_END_NAMESPACE