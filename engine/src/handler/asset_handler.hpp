#pragma once

#include <unordered_map>
#include <variant>

#include "util/audio.hpp"
#include "util/font.hpp"
#include "util/texture.hpp"
#include "util/types.hpp"

using Asset = std::variant<Texture, Font, Audio>;

class AssetHandler
{
   public:
	AssetHandler() = default;
	~AssetHandler() = default;

	void unload();

	AssetID add(Asset asset);
	void remove(AssetID id);
	Asset *get(AssetID id);

	template <typename T>
	T *getAs(AssetID id)
	{
		Asset *a = get(id);
		return a ? std::get_if<T>(a) : nullptr;
	}

   private:
	AssetID m_counter = 0;
	std::unordered_map<AssetID, Asset> m_assets;
};