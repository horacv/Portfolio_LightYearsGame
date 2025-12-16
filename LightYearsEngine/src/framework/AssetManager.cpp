#include "framework/AssetManager.h"

namespace ly
{

    Unique<AssetManager> AssetManager::mAssetManager(nullptr);

    AssetManager& AssetManager::Get()
    {
        if (!mAssetManager)
        {
            mAssetManager = Unique<AssetManager>(new AssetManager);
        }
        return *mAssetManager;
    }

    void AssetManager::SetAssetRootDirectory(const std::string& directory)
    {
        mRootDirectory = directory;
    }

    Shared<sf::Texture> AssetManager::LoadTexture(const std::string &path)
    {
        return LoadAsset(path, mLoadedTextures);
    }

    Shared<sf::Font> AssetManager::LoadFont(const std::string& path)
    {
        return LoadAsset(path, mLoadedFonts);
    }

    void AssetManager::ClearUnusedAssets()
    {
        ClearUnusedAssets(mLoadedTextures);
        ClearUnusedAssets(mLoadedFonts);
    }
}