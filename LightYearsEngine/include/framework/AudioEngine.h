#ifndef ENGINE_AUDIO_DEVICE_H
#define ENGINE_AUDIO_DEVICE_H

#include "Core.h"
#include "fmod_studio.hpp"

using StudioSystem = FMOD::Studio::System;
using AudioBank = FMOD::Studio::Bank;
using AudioInstance = FMOD::Studio::EventInstance;
using AudioBus = FMOD::Studio::Bus;
using AudioDescription = FMOD::Studio::EventDescription;

struct AudioVector2D
{
    float x;
    float y;
};

namespace ly
{
    class AudioEngine final
    {
    public:
        ~AudioEngine();

        static AudioEngine& Get();

        static bool Initialize();
        static void Terminate();

        static void SetSoundBankRootDirectory(const std::string& directory);
        static void SetMasterSoundBankFiles(const std::string& master, const std::string& strings);

        static bool IsInitialized();

        static void SetWindowSize(unsigned int width, unsigned int height);
        static void Update();

        static bool LoadSoundBank(const std::string& filePath, AudioBank*& outBankPtr);
        static bool LoadSoundBank(const std::string& filePath);

        static AudioInstance* PlayEvent(const std::string& studioPath,
            bool autoStart = true, bool autoRelease = true);
        static AudioInstance* PlayEventAtLocation(const std::string& studioPath,
            const AudioVector2D& Location, bool autoStart = true, bool autoRelease = true);

        static bool StopAllEventsInBus(const std::string& studioPath, bool allowFadeOut = true);
        static bool PauseAllEventsInBus(const std::string& studioPath, bool bPaused);

        static bool SetGlobalParameterByNameWithLabel(const std::string& name, const std::string& label);
        static bool SetGlobalParameterByName(const std::string& name, float value);

    protected:
        AudioEngine();

    private:
        static Unique<AudioEngine> sInstance;
        StudioSystem* mStudioSystem;
        unsigned int mWindowWidth;
        unsigned int mWindowHeight;
        bool bIsInitialized;
        bool bAreMainBanksLoaded;
        std::string mSoundBankRootDirectory;
        std::string mMasterBankFile;
        std::string mMasterStringsBankFile;

        // Helper function to convert the renderer's vector axis to FMOD's
        [[nodiscard]] static AudioVector2D Vector2FlipYAxis(AudioVector2D location);
    };
}

#endif
