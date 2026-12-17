//MyGUI is linked statically into the game since 1.1.0.917, so there is no MyGUIEngine.dll to link against.
//The MyGUI functions the mod uses are either implemented here or call the game's own copy.

#include <MyGUI.h>
#include <MyGUI_TextIterator.h>

#include <Windows.h>
#include <cstdint>
#include <typeinfo>

#define MYGUI_GUI_INSTANCE_OFFSET 0x1A89A50
#define MYGUI_LAYOUT_MANAGER_INSTANCE_OFFSET 0x1A89A58
#define MYGUI_RENDER_MANAGER_INSTANCE_OFFSET 0x1A89A48

#define MYGUI_GUI_CREATE_WIDGET_T_OFFSET 0x116A2F0
#define MYGUI_WIDGET_CREATE_WIDGET_T_OFFSET 0x1165410
#define MYGUI_WIDGET_SET_COLOUR_OFFSET 0x1166610
#define MYGUI_WIDGET_GET_VISIBLE_OFFSET 0x1165FD0
#define MYGUI_LAYOUT_MANAGER_LOAD_LAYOUT_OFFSET 0x116D440
#define MYGUI_ITEM_BOX_INSERT_ITEM_AT_OFFSET 0x117CD10
#define MYGUI_ITEM_BOX_GET_WIDGET_BY_INDEX_OFFSET 0x117C6D0
#define MYGUI_ITEM_BOX_GET_INDEX_BY_WIDGET_OFFSET 0x117B460
#define MYGUI_IMAGE_BOX_SET_IMAGE_TEXTURE_OFFSET 0x11776C0
#define MYGUI_IMAGE_BOX_SET_IMAGE_COORD_OFFSET 0x1177520
#define MYGUI_TEXT_BOX_SET_CAPTION_WITH_REPLACING_OFFSET 0x1178EA0
#define MYGUI_EDIT_BOX_SET_EDIT_READ_ONLY_OFFSET 0x118C120
#define MYGUI_EDIT_BOX_SET_MAX_TEXT_LENGTH_OFFSET 0x118C380
#define MYGUI_BUTTON_SET_STATE_SELECTED_OFFSET 0x118DD20
#define MYGUI_SCROLL_BAR_SET_SCROLL_POSITION_OFFSET 0x1186950
#define MYGUI_SCROLL_BAR_SET_SCROLL_RANGE_OFFSET 0x1186980

template<typename T>
inline static T GetGameFunction(std::uintptr_t offset)
{
	return reinterpret_cast<T>(std::uintptr_t(GetModuleHandle(NULL)) + offset);
}

namespace MyGUI
{
	void* GetGameSingleton(const std::type_info& _type)
	{
		std::uintptr_t v_offset = 0;
		if (_type == typeid(Gui)) v_offset = MYGUI_GUI_INSTANCE_OFFSET;
		else if (_type == typeid(LayoutManager)) v_offset = MYGUI_LAYOUT_MANAGER_INSTANCE_OFFSET;
		else if (_type == typeid(RenderManager)) v_offset = MYGUI_RENDER_MANAGER_INSTANCE_OFFSET;

		if (v_offset == 0)
			return nullptr;

		return *reinterpret_cast<void**>(std::uintptr_t(GetModuleHandle(NULL)) + v_offset);
	}

	//The mod doesn't need MyGUI logs
	LogManager& LogManager::getInstance()
	{
		alignas(16) static char s_dummy[sizeof(void*) * 32];
		return *reinterpret_cast<LogManager*>(s_dummy);
	}

	void LogManager::log(const std::string& _section, LogLevel _level, const std::string& _message, const char* _file, int _line) {}

	Colour::Colour(float _red, float _green, float _blue, float _alpha) :
		red(_red),
		green(_green),
		blue(_blue),
		alpha(_alpha)
	{}

	const std::string& Widget::getName() const
	{
		return mName;
	}

	Widget* Widget::findWidget(const std::string& _name)
	{
		if (_name == mName)
			return this;

		if (mWidgetClient != nullptr && mWidgetClient != this)
			return mWidgetClient->findWidget(_name);

		for (Widget* v_pChild : mWidgetChild)
		{
			Widget* v_pFound = v_pChild->findWidget(_name);
			if (v_pFound) return v_pFound;
		}

		return nullptr;
	}

	void Widget::setPosition(int _left, int _top)
	{
		this->setPosition(IntPoint(_left, _top));
	}

	Widget* Widget::createWidgetT(const std::string& _type, const std::string& _skin, const IntCoord& _coord, Align _align, const std::string& _name)
	{
		return this->createWidgetT(WidgetStyle::Child, _type, _skin, _coord, _align, "", _name);
	}

	void WidgetInput::setNeedKeyFocus(bool _value)
	{
		mNeedKeyFocus = _value;
	}

	void WidgetInput::setNeedMouseFocus(bool _value)
	{
		mNeedMouseFocus = _value;
	}

	void UserData::setUserData(Any _data)
	{
		mUserData = _data;
	}

	size_t ItemBox::getItemCount() const
	{
		return mItemsInfo.size();
	}

	void ItemBox::addItem(Any _data, bool update)
	{
		this->insertItemAt(ITEM_NONE, _data, update);
	}

	size_t ScrollBar::getScrollPosition() const
	{
		return mScrollPosition;
	}

	void EditBox::setOnlyText(const UString& _text)
	{
		this->setCaption(TextIterator::toTagsString(_text));
	}

	UString TextIterator::toTagsString(const UString& _text)
	{
		UString v_text(_text);
		for (UString::iterator v_iter = v_text.begin(); v_iter != v_text.end(); ++v_iter)
		{
			if (*v_iter == L'#')
				v_iter = v_text.insert(++v_iter, L'#');
		}

		return v_text;
	}

	Widget* Gui::createWidgetT(const std::string& _type, const std::string& _skin, const IntCoord& _coord, Align _align, const std::string& _layer, const std::string& _name)
	{
		using t_func = Widget* (*)(Gui*, const std::string*, const std::string*, const IntCoord*, Align, const std::string*, const std::string*);
		return GetGameFunction<t_func>(MYGUI_GUI_CREATE_WIDGET_T_OFFSET)(this, &_type, &_skin, &_coord, _align, &_layer, &_name);
	}

	Widget* Widget::createWidgetT(WidgetStyle _style, const std::string& _type, const std::string& _skin, const IntCoord& _coord, Align _align, const std::string& _layer, const std::string& _name)
	{
		using t_func = Widget* (*)(Widget*, WidgetStyle, const std::string*, const std::string*, const IntCoord*, Align, const std::string*, const std::string*);
		return GetGameFunction<t_func>(MYGUI_WIDGET_CREATE_WIDGET_T_OFFSET)(this, _style, &_type, &_skin, &_coord, _align, &_layer, &_name);
	}

	void Widget::setColour(const Colour& _value)
	{
		using t_func = void (*)(Widget*, const Colour*);
		GetGameFunction<t_func>(MYGUI_WIDGET_SET_COLOUR_OFFSET)(this, &_value);
	}

	bool Widget::getVisible() const
	{
		using t_func = bool (*)(const Widget*);
		return GetGameFunction<t_func>(MYGUI_WIDGET_GET_VISIBLE_OFFSET)(this);
	}

	VectorWidgetPtr LayoutManager::loadLayout(const std::string& _file, const std::string& _prefix, Widget* _parent)
	{
		//The result is returned through a hidden pointer after this
		using t_func = VectorWidgetPtr* (*)(LayoutManager*, VectorWidgetPtr*, const std::string*, const std::string*, Widget*);

		alignas(VectorWidgetPtr) unsigned char v_storage[sizeof(VectorWidgetPtr)];
		VectorWidgetPtr* v_pResult = reinterpret_cast<VectorWidgetPtr*>(v_storage);
		GetGameFunction<t_func>(MYGUI_LAYOUT_MANAGER_LOAD_LAYOUT_OFFSET)(this, v_pResult, &_file, &_prefix, _parent);

		VectorWidgetPtr v_out(std::move(*v_pResult));
		v_pResult->~VectorWidgetPtr();
		return v_out;
	}

	void ItemBox::insertItemAt(size_t _index, Any _data, bool update)
	{
		using t_func = void (*)(ItemBox*, size_t, Any, bool);
		GetGameFunction<t_func>(MYGUI_ITEM_BOX_INSERT_ITEM_AT_OFFSET)(this, _index, _data, update);
	}

	Widget* ItemBox::getWidgetByIndex(size_t _index)
	{
		using t_func = Widget* (*)(ItemBox*, size_t);
		return GetGameFunction<t_func>(MYGUI_ITEM_BOX_GET_WIDGET_BY_INDEX_OFFSET)(this, _index);
	}

	size_t ItemBox::getIndexByWidget(Widget* _widget)
	{
		using t_func = size_t (*)(ItemBox*, Widget*);
		return GetGameFunction<t_func>(MYGUI_ITEM_BOX_GET_INDEX_BY_WIDGET_OFFSET)(this, _widget);
	}

	void ImageBox::setImageTexture(const std::string& _value)
	{
		using t_func = void (*)(ImageBox*, const std::string*);
		GetGameFunction<t_func>(MYGUI_IMAGE_BOX_SET_IMAGE_TEXTURE_OFFSET)(this, &_value);
	}

	void ImageBox::setImageCoord(const IntCoord& _value)
	{
		using t_func = void (*)(ImageBox*, const IntCoord*);
		GetGameFunction<t_func>(MYGUI_IMAGE_BOX_SET_IMAGE_COORD_OFFSET)(this, &_value);
	}

	void TextBox::setCaptionWithReplacing(const std::string& _value)
	{
		using t_func = void (*)(TextBox*, const std::string*);
		GetGameFunction<t_func>(MYGUI_TEXT_BOX_SET_CAPTION_WITH_REPLACING_OFFSET)(this, &_value);
	}

	void EditBox::setEditReadOnly(bool _value)
	{
		using t_func = void (*)(EditBox*, bool);
		GetGameFunction<t_func>(MYGUI_EDIT_BOX_SET_EDIT_READ_ONLY_OFFSET)(this, _value);
	}

	void EditBox::setMaxTextLength(size_t _value)
	{
		using t_func = void (*)(EditBox*, size_t);
		GetGameFunction<t_func>(MYGUI_EDIT_BOX_SET_MAX_TEXT_LENGTH_OFFSET)(this, _value);
	}

	void Button::setStateSelected(bool _value)
	{
		using t_func = void (*)(Button*, bool);
		GetGameFunction<t_func>(MYGUI_BUTTON_SET_STATE_SELECTED_OFFSET)(this, _value);
	}

	void ScrollBar::setScrollPosition(size_t _value)
	{
		using t_func = void (*)(ScrollBar*, size_t);
		GetGameFunction<t_func>(MYGUI_SCROLL_BAR_SET_SCROLL_POSITION_OFFSET)(this, _value);
	}

	void ScrollBar::setScrollRange(size_t _value)
	{
		using t_func = void (*)(ScrollBar*, size_t);
		GetGameFunction<t_func>(MYGUI_SCROLL_BAR_SET_SCROLL_RANGE_OFFSET)(this, _value);
	}
}
