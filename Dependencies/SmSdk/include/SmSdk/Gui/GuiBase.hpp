#pragma once

#include "SmSdk/unreferenced_params.hpp"
#include "SmSdk/mygui_include.hpp"

#include "SmSdk/Gui/GuiInterface.hpp"

SMSDK_BEGIN_NAMESPACE

class GuiBase
{
	SDK_PUB virtual ~GuiBase() = default;

	SDK_PUB virtual void initialize() { /* implemented by the game */ }
	SDK_PUB virtual void destroyWidgets() { /* implemented by the game */ }
	SDK_PUB virtual void open() { /* implemented by the game */ }
	SDK_PUB virtual void close() { /* implemented by the game */ }
	SDK_PUB virtual bool isActive()
#if defined(SMSDK_ENABLE_MYGUI)
	{
		return m_pMainPanel && m_pMainPanel->getVisible();
	}
#else
	{
		return false;
	}
#endif

	SDK_PUB virtual void setFocus(const std::string& widget) { SMSDK_UNREF(widget); /* implemented by the game */ }

	/* 0x0008 */ SDK_PUB MyGUI::Widget* m_pMainPanel;
	/* 0x0010 */ SDK_PUB GuiInterface* m_pGuiInterface;
	/* 0x0018 */ SDK_PRI std::string m_openSound; 
	/* 0x0038 */ SDK_PRI std::string m_closeSound;
	/* 0x0058 */ SDK_PRI void* m_pUnknown58;
	/* 0x0060 */ SDK_PRI void* m_pUnknown60;
	/* 0x0068 */ SDK_PRI void* m_pUnknown68;
}; // Size: 0x70

static_assert(sizeof(GuiBase) == 0x70, "GuiBase: Incorrect Size");

SMSDK_END_NAMESPACE