#pragma once

#include <cstdint>
#include <memory>
#include <functional>

class KeybindHandler
{
   public:
	KeybindHandler() = default;
	~KeybindHandler() = default;

	KeybindHandler(const KeybindHandler &) = delete;
	KeybindHandler &operator=(const KeybindHandler &) = delete;
	KeybindHandler(KeybindHandler &&) = delete;
	KeybindHandler &operator=(KeybindHandler &&) = delete;

	struct Keybind
	{
		uint32_t key;
		std::function<void()> onKeyDown;
		std::function<void()> onKeyUp;
	};

	void addKeybind(std::unique_ptr<Keybind> keybind);
	void removeKeybind(Keybind *keybind);
	bool keyExists(uint32_t key);
	Keybind *getKeybind(uint32_t key);

   private:
	std::vector<std::unique_ptr<Keybind>> m_keybinds;
};