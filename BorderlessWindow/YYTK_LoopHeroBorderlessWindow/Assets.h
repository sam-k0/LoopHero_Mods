#pragma once
#include "Filesystem.h"
#include <SDK.hpp>
#include <string>
// Asset Loading and changing
namespace Assets {
    
    // Adds a new sprite to the game. Filepath is relative to the mod's asset directory
    double AddSprite(std::string filepath, int imgnum, bool removebg, bool smooth, int xorig, int yorig)
    {
        std::string fullpath = Filesys::GetAssetDir(gPluginName) + filepath;

        //PrintMessage(Color::CLR_AQUA, "%s", fullpath.c_str());

        // Check if the file exists
        if (!Filesys::FileExists(fullpath))
        {
            Misc::Print("Asset could not be resolved: " + fullpath, CLR_RED);
            return -1.0;
        }

        // Load the sprite
        YYRValue spriteref;
        CallBuiltin(spriteref, "sprite_add", nullptr, nullptr, { fullpath.c_str(), (double)imgnum, removebg, smooth, (double)xorig, (double)yorig });
        double res = static_cast<double>(spriteref);
        if (res != -1.0)
        {
            Misc::Print("Loaded asset: " + fullpath, CLR_GREEN);
        }
        return res; // return the sprite id
    }

    // Gets the number of subimages
    double GetSpriteImgnum(double spriteID)
    {
        YYRValue spritenum;
        CallBuiltin(spritenum, "sprite_get_number", nullptr, nullptr, { spriteID });
        return static_cast<double>(spritenum);
    }

    double GetSpriteWidth(double spriteID)
    {
        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_get_width", nullptr, nullptr, { spriteID });
        return static_cast<double>(yyrval);
    }

    double GetSpriteHeight(double spriteID)
    {
        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_get_height", nullptr, nullptr, { spriteID });
        return static_cast<double>(yyrval);
    }

    // Gets w and h and writes it back to width and height params
    void GetSpriteDimensions(double spriteID, double& width, double& height)
    {
        width = GetSpriteWidth(spriteID);
        height = GetSpriteHeight(spriteID);
    }

    double GetSpriteOffsetX(double spriteID)
    {
        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_get_xoffset", nullptr, nullptr, { spriteID });
        return static_cast<double>(yyrval);
    }

    double GetSpriteOffsetY(double spriteID)
    {
        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_get_yoffset", nullptr, nullptr, { spriteID });
        return static_cast<double>(yyrval);
    }

    void GetSpriteOffsets(double spriteID, double& xoff, double& yoff)
    {
        xoff = GetSpriteOffsetX(spriteID);
        yoff = GetSpriteOffsetY(spriteID);
    }

    void SetSpriteOffset(double spriteID, double xoff, double yoff)
    {     
        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_set_offset", nullptr, nullptr, { spriteID, xoff, yoff });        
    }

    //Replaces the spriteID with a sprite from fpath permanently. fpath is relative to the mod's asset directory
    void SpriteReplace(double spriteID, std::string fpath, double imgnum, bool removebg, bool smooth, double xorig, double yorig)
    {
        std::string fullpath = Filesys::GetAssetDir(gPluginName) + fpath;

        //PrintMessage(Color::CLR_AQUA, "%s", fullpath.c_str());

        // Check if the file exists
        if (!Filesys::FileExists(fullpath))
        {
            Misc::Print("Asset could not be resolved: " + fullpath, CLR_RED);
            return;
        }

        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_replace", nullptr, nullptr, {spriteID, fullpath, imgnum, removebg, smooth, xorig, yorig});
        Misc::Print("Replaced asset: " + fullpath, CLR_GREEN);
    }

    // only works on runtime-loaded assets
    void SpriteDelete(double spriteID)
    {
        YYRValue yyrval;
        CallBuiltin(yyrval, "sprite_delete", nullptr, nullptr, { spriteID });       
    }
}