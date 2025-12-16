#ifndef ENGINE_ASSET_MANAGER_H
#define ENGINE_ASSET_MANAGER_H

#include "Core.h"
#include <SFML/Graphics.hpp>

namespace ly
{
    /**/
    class AssetManager
    {
    public:
        static AssetManager& Get();

        void SetAssetRootDirectory(const std::string& directory);

        Shared<sf::Texture> LoadTexture(const std::string& path);
        Shared<sf::Font> LoadFont(const std::string& path);
        void ClearUnusedAssets();

    protected:
        AssetManager() = default;

    private:
        std::string mRootDirectory;

        static Unique<AssetManager> mAssetManager;
        Dictionary<std::string, Shared<sf::Texture>> mLoadedTextures;
        Dictionary<std::string, Shared<sf::Font>> mLoadedFonts;

        template<typename T>
        Shared<T> LoadAsset(const std::string& path, Dictionary<std::string, Shared<T>>& container);
        template<typename T>
        void ClearUnusedAssets(Dictionary<std::string, Shared<T>>& container);
    };

    template<typename T>
    Shared<T> AssetManager::LoadAsset(const std::string& path, Dictionary<std::string, Shared<T>>& container)
    {
        const auto asset = container.find(path);
        if (asset != container.end())
        {
            return asset->second;
        }

        if (Shared<T> newAsset(new T()); newAsset->loadFromFile(mRootDirectory + path))
        {
            container.insert(make_pair(path, newAsset));
            return newAsset;
        }
        return nullptr;
    }

    template<typename T>
    void AssetManager::ClearUnusedAssets(Dictionary<std::string, Shared<T>>& container)
    {
        for (auto iter = container.begin(); iter != container.end();)
        {
            if (const long useCount = iter->second.use_count(); useCount <= 1)
            {
                iter = container.erase(iter);
            }
            else
            {
                ++iter;
            }
        }
    }
}
#endif
