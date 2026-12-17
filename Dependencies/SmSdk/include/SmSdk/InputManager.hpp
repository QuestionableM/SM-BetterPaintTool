#pragma once

#include "SmSdk/config.hpp"

#include <string>
#include <deque>

SMSDK_BEGIN_NAMESPACE

enum EKeyState : uint32_t
{
	EKeyState_None = 0,
	EKeyState_Press = 1,
	EKeyState_Hold = 2
};

enum EMouseButton : uint32_t
{
	EMouseButton_Left = 0,
	EMouseButton_Right = 1,
	EMouseButton_Middle = 2,
	EMouseButton_Button1 = 3,
	EMouseButton_Button2 = 4
};

enum EInputEventType : uint32_t
{
	InputEventType_Keyboard = 0x0,
	InputEventType_Mouse = 0x2,
	InputEventType_MouseScroll = 0x3,
	InputEventType_MouseMove = 0x4,
};


struct MouseData
{
	/* 0x0000 */ SDK_PUB std::int32_t m_x;
	/* 0x0004 */ SDK_PUB std::int32_t m_y;
	/* 0x0008 */ SDK_PUB std::int32_t m_scroll;
}; // Size: 0xC

static_assert(sizeof(MouseData) == 0xC, "MouseData: Incorrect Size");

struct InputEvent
{
	/* 0x0000 */ SDK_PUB EInputEventType m_eventType;
	/* 0x0004 */ SDK_PRI char pad_0x4[0x4];
	/* 0x0008 */ SDK_PUB std::wstring m_someName;
	/* 0x0028 */ SDK_PRI char pad_0x28[0x20];
}; // Size: 0x48

static_assert(sizeof(InputEvent) == 0x48, "InputEvent: Incorrect Size");

class InputManager
{
	REMOVE_COPY_CONSTRUCTORS(InputManager);

	SDK_PUB static InputManager* GetInstance();

	SDK_PUB inline bool _isKeyPressed(char cKey) const
	{
		return m_uKeyStates[std::uint8_t(cKey)] == EKeyState_Press;
	}

	SDK_PUB inline bool _isKeyHeld(char cKey) const
	{
		return m_uKeyStates[std::uint8_t(cKey)] == EKeyState_Hold;
	}

	SDK_PUB inline bool _isMouseButtonPressed(EMouseButton eBtn) const
	{
		return m_uMouseBtnStates[eBtn] == EKeyState_Press;
	}

	SDK_PUB inline bool _isMouseButtonHeld(EMouseButton eBtn) const
	{
		return m_uMouseBtnStates[eBtn] == EKeyState_Hold;
	}

	SDK_PUB inline static bool IsKeyPressed(char cKey)
	{
		InputManager* pInputManager = InputManager::GetInstance();
		if (!pInputManager)
			return false;

		return pInputManager->_isKeyPressed(cKey);
	}

	SDK_PUB inline static bool IsKeyHeld(char cKey)
	{
		InputManager* pInputManager = InputManager::GetInstance();
		if (!pInputManager)
			return false;

		return pInputManager->_isKeyHeld(cKey);
	}

	SDK_PUB inline static bool IsMouseButtonPressed(EMouseButton eBtn)
	{
		InputManager* pInputManager = InputManager::GetInstance();
		if (!pInputManager)
			return false;

		return pInputManager->_isMouseButtonPressed(eBtn);
	}

	SDK_PUB inline static bool IsMouseButtonHeld(EMouseButton eBtn)
	{
		InputManager* pInputManager = InputManager::GetInstance();
		if (!pInputManager)
			return false;

		return pInputManager->_isMouseButtonHeld(eBtn);
	}

	SDK_PUB inline static std::int32_t GetMouseScrollDelta()
	{
		InputManager* pInputManager = InputManager::GetInstance();
		if (!pInputManager)
			return false;

		return pInputManager->m_deltaMouseData.m_scroll;
	}

	/* 0x0000 */ SDK_PRI char pad_0x0[0x20];
	/* 0x0020 */ SDK_PUB MouseData m_currentMouseData;
	/* 0x002C */ SDK_PUB MouseData m_prevMouseData;
	/* 0x0038 */ SDK_PUB MouseData m_deltaMouseData;
	/* 0x0044 */ SDK_PRI char pad_0x44[0x4];
	/* 0x0048 */ SDK_PUB std::uint64_t m_keyDownBits[4];
	/* 0x0068 */ SDK_PUB std::uint64_t m_prevKeyDownBits[4];
	/* 0x0088 */ SDK_PUB std::uint8_t m_uKeyStates[256];
	/* 0x0188 */ SDK_PRI char pad_0x188[0x60];
	/* 0x01E8 */ SDK_PUB std::uint8_t m_uMouseBtnStates[5];
	/* 0x01ED */ SDK_PRI char pad_0x1ED[0x3];
	/* 0x01F0 */ SDK_PUB std::deque<InputEvent> m_deqInputQueue;
	/* 0x0218 */ SDK_PRI char pad_0x218[0x4];
	/* 0x021C */ SDK_PUB float m_fCrashTimer;
	/* 0x0220 */ SDK_PRI char pad_0x220[0x8];
}; // Size: 0x228

static_assert(offsetof(InputManager, InputManager::m_deltaMouseData) == 0x38, "InputManager::m_deltaMouseData: Incorrect offset");
static_assert(offsetof(InputManager, InputManager::m_uKeyStates) == 0x88, "InputManager::m_uKeyStates: Incorrect offset");
static_assert(offsetof(InputManager, InputManager::m_uMouseBtnStates) == 0x1E8, "InputManager::m_uMouseBtnStates: Incorrect offset");
static_assert(offsetof(InputManager, InputManager::m_deqInputQueue) == 0x1F0, "InputManager::m_deqInputQueue: Incorrect offset");
static_assert(offsetof(InputManager, InputManager::m_fCrashTimer) == 0x21C, "InputManager::m_fCrashTimer: Incorrect offset");

SMSDK_END_NAMESPACE