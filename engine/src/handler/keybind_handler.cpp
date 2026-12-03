#include "handler/keybind_handler.hpp"

#include <algorithm>
#include <cstdint>

void KeybindHandler::addKeybind(std::unique_ptr<Keybind> keybind)
{
	m_keybinds.push_back(std::move(keybind));
}

void KeybindHandler::removeKeybind(Keybind *keybind)
{
	std::erase_if(
		m_keybinds,
		[keybind](const std::unique_ptr<Keybind> &keybind1)
		{ return keybind->key == keybind1->key; });
}

bool KeybindHandler::keyExists(uint32_t key)
{
	return std::any_of(
		m_keybinds.begin(),
		m_keybinds.end(),
		[key](const std::unique_ptr<Keybind> &keybind) { return key == keybind->key; });
}

KeybindHandler::Keybind *KeybindHandler::getKeybind(uint32_t key)
{
	auto keybind = std::find_if(
		m_keybinds.begin(),
		m_keybinds.end(),
		[key](const std::unique_ptr<Keybind> &keybind) { return key == keybind->key; });

	if (keybind == m_keybinds.end()) return nullptr;

	return keybind->get();
}