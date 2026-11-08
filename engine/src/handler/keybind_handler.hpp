#pragma once

#include <memory>
#include <functional>

class KeybindHandler
{
   public:
	struct Keybind
	{
		std::uint32_t key;
		std::function<void()> onKeyDown;
		std::function<void()> onKeyUp;
	};

	void addKeybind(std::unique_ptr<Keybind> keybind);
	void removeKeybind(Keybind *keybind);
	bool keyExists(std::uint32_t key);
	Keybind *getKeybind(std::uint32_t key);

   private:
	std::vector<std::unique_ptr<Keybind>> m_keybinds;
};