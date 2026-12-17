#include "SmSdk/Player.hpp"

#include "SmSdk/CharacterManager.hpp"
#include "SmSdk/win_include.hpp"
#include "SmSdk/offsets.hpp"
#include "SmSdk/config.hpp"

SMSDK_USE_NAMESPACE

Character* Player::getCharacter() const
{
	using t_get_character = void (*)(const Player*, std::shared_ptr<Character>*);

	std::shared_ptr<Character> pCharacter;
	reinterpret_cast<t_get_character>(std::uintptr_t(GetModuleHandle(NULL)) + SM_FUNC_PLAYER_GET_CHARACTER_OFFSET)(this, &pCharacter);
	return pCharacter.get();
}

bool Player::characterExists() const
{
	return this->getCharacter() != nullptr;
}