#pragma once

#include "Core/Assets/Utilities/AssetEnums.h"
#include "Core/Utilities/Constants.h"
#include "Core/Utilities/Constants.h"


namespace Mint::Core
{
    enum class TextureType: uint8
    {
        None,
        Texture2D
    };

    struct TextureMetaData
    {
        uint32 ID;
        String Name;
        String Path;
        TextureType Type = TextureType::None;
        AssetLoadContext LoadContext = AssetLoadContext::Runtime;

        static TextureMetaData DefaultAlbedo;
        static TextureMetaData DefaultSpecular;

        static TextureMetaData BrickAlbedo;
        static TextureMetaData BrickSpecular;

        static TextureMetaData StoneAlbedo;
        static TextureMetaData StoneSpecular;

        static TextureMetaData CrateAlbedo;
        static TextureMetaData CrateSpecular;

        static TextureMetaData StartGame;
        static TextureMetaData WinGame;
        static TextureMetaData LoseGame;
    };

    inline TextureMetaData TextureMetaData::DefaultAlbedo = {

        1,
        "Default Albedo",
        Paths::Textures::Default::Albedo,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::DefaultSpecular = {

        2,
        "Default Specular",
        Paths::Textures::Default::Albedo,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };


    inline TextureMetaData TextureMetaData::BrickAlbedo = {

        3,
        "Brick Albedo",
        Paths::Textures::Brick::Albedo,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::BrickSpecular = {

        4,
        "Brick Specular",
        Paths::Textures::Brick::Specular,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::StoneAlbedo = {

        5,
        "Stone Albedo",
        Paths::Textures::Stone::Albedo,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::StoneSpecular = {

        6,
        "Stone Specular",
        Paths::Textures::Stone::Specular,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::CrateAlbedo = {

        7,
        "Crate Albedo",
        Paths::Textures::Crate::Albedo,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::CrateSpecular = {

        8,
        "Crate Specular",
        Paths::Textures::Crate::Specular,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::StartGame = {

        9,
        "Start Game",
        Paths::Textures::Game::Start,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::WinGame = {

        10,
        "Win Game",
        Paths::Textures::Game::Win,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

    inline TextureMetaData TextureMetaData::LoseGame = {

        11,
        "Lose Game",
        Paths::Textures::Game::Lose,
        TextureType::Texture2D,
        AssetLoadContext::Engine
    };

}
