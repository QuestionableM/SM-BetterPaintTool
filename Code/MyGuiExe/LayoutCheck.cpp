//Makes sure the MyGUI headers match the MyGUI build inside the game
#include <cstddef>
#include <string>
#include <vector>
#include <map>
#include <memory>

#define private public
#define protected public
#include <MyGUI.h>
#undef private
#undef protected

static_assert(offsetof(MyGUI::WidgetInput, mNeedKeyFocus) == 0x15A, "WidgetInput::mNeedKeyFocus: Incorrect offset");
static_assert(offsetof(MyGUI::WidgetInput, mNeedMouseFocus) == 0x15B, "WidgetInput::mNeedMouseFocus: Incorrect offset");

static_assert(offsetof(MyGUI::Widget, mWidgetClient) == 0x2E8, "Widget::mWidgetClient: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mWidgetChild) == 0x2F0, "Widget::mWidgetChild: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mEnabled) == 0x320, "Widget::mEnabled: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mVisible) == 0x322, "Widget::mVisible: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mInheritsVisible) == 0x323, "Widget::mInheritsVisible: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mAlpha) == 0x324, "Widget::mAlpha: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mName) == 0x330, "Widget::mName: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mParent) == 0x350, "Widget::mParent: Incorrect offset");
static_assert(offsetof(MyGUI::Widget, mAlign) == 0x368, "Widget::mAlign: Incorrect offset");
static_assert(sizeof(MyGUI::Widget) == 0x370, "Widget: Incorrect Size");

static_assert(offsetof(MyGUI::ScrollBar, eventScrollChangePosition) == 0x370, "ScrollBar::eventScrollChangePosition: Incorrect offset");
static_assert(offsetof(MyGUI::ScrollBar, mScrollRange) == 0x3C0, "ScrollBar::mScrollRange: Incorrect offset");
static_assert(offsetof(MyGUI::ScrollBar, mScrollPosition) == 0x3C8, "ScrollBar::mScrollPosition: Incorrect offset");

static_assert(offsetof(MyGUI::ItemBox, requestCreateWidgetItem) == 0x490, "ItemBox::requestCreateWidgetItem: Incorrect offset");
static_assert(offsetof(MyGUI::ItemBox, requestCoordItem) == 0x498, "ItemBox::requestCoordItem: Incorrect offset");
static_assert(offsetof(MyGUI::ItemBox, requestDrawItem) == 0x4A0, "ItemBox::requestDrawItem: Incorrect offset");
static_assert(offsetof(MyGUI::ItemBox, mVectorItems) == 0x4E8, "ItemBox::mVectorItems: Incorrect offset");
static_assert(offsetof(MyGUI::ItemBox, mIndexSelect) == 0x528, "ItemBox::mIndexSelect: Incorrect offset");
static_assert(offsetof(MyGUI::ItemBox, mItemsInfo) == 0x550, "ItemBox::mItemsInfo: Incorrect offset");
static_assert(offsetof(MyGUI::ItemBox, mAlignVert) == 0x578, "ItemBox::mAlignVert: Incorrect offset");

static_assert(offsetof(MyGUI::EditBox, mIsPressed) == 0x3F0, "EditBox::mIsPressed: Incorrect offset");
static_assert(offsetof(MyGUI::EditBox, mCharPassword) == 0x4D0, "EditBox::mCharPassword: Incorrect offset");
static_assert(offsetof(MyGUI::EditBox, mMaxTextLength) == 0x4D8, "EditBox::mMaxTextLength: Incorrect offset");
static_assert(offsetof(MyGUI::EditBox, mClientText) == 0x4E0, "EditBox::mClientText: Incorrect offset");

static_assert(sizeof(MyGUI::delegates::DelegateFunction<MyGUI::ItemBox*, size_t>) == 0x58, "DelegateFunction: Incorrect Size");
static_assert(sizeof(MyGUI::delegates::Delegate<MyGUI::ItemBox*, MyGUI::Widget*>) == 0x8, "Delegate: Incorrect Size");
static_assert(sizeof(MyGUI::delegates::MultiDelegate<MyGUI::ItemBox*, size_t>) == 0x10, "MultiDelegate: Incorrect Size");
static_assert(sizeof(MyGUI::Any) == 0x8, "Any: Incorrect Size");
