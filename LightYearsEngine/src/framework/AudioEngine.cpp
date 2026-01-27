#include "framework/AudioEngine.h"

#include "framework/MathUtility.h"

namespace ly
{
    Unique<AudioEngine> AudioEngine::sInstance(nullptr);

    AudioEngine::AudioEngine()
    : mStudioSystem(nullptr)
    , mWindowWidth(0)
    , mWindowHeight(0)
    , bIsInitialized(false)
    , bAreMainBanksLoaded(false)
    {}

    AudioEngine::~AudioEngine()
    {
        Terminate();
    }

    AudioEngine& AudioEngine::Get()
    {
        if (!sInstance)
        {
            sInstance = std::unique_ptr<AudioEngine>(new AudioEngine());
        }
        return *sInstance;
    }

    bool AudioEngine::Initialize()
    {
        if (IsInitialized()) { return true; } // Already Initialized

        AudioEngine& audioEngine = Get();
        if (StudioSystem::create(&audioEngine.mStudioSystem) != FMOD_OK) { return false; }

        constexpr int maxChannels = 64;
        FMOD_STUDIO_INITFLAGS studio_init_flags = FMOD_STUDIO_INIT_NORMAL;
        FMOD_INITFLAGS init_flags = FMOD_INIT_NORMAL;

#ifdef _DEBUG
        studio_init_flags = FMOD_STUDIO_INIT_NORMAL | FMOD_STUDIO_INIT_LIVEUPDATE | FMOD_STUDIO_INIT_MEMORY_TRACKING;
        init_flags = FMOD_INIT_NORMAL | FMOD_INIT_PROFILE_ENABLE | FMOD_INIT_MEMORY_TRACKING | FMOD_INIT_PROFILE_METER_ALL;
#endif

        // INIT
        if (audioEngine.mStudioSystem->initialize(maxChannels,studio_init_flags, init_flags,nullptr) != FMOD_OK) { return false; }
        audioEngine.bIsInitialized = true;

        // LISTENER
        FMOD_3D_ATTRIBUTES listenerAttributes;
        const auto attenuationPosition = FMOD_VECTOR(static_cast<float>(audioEngine.mWindowWidth) * 0.5f,
            static_cast<float>(audioEngine.mWindowHeight) * 0.5f, 0.0f);
        listenerAttributes.forward = { 0.0f, 0.0f, 1.0f };
        listenerAttributes.up = { 0.0f, 1.0f, 0.0f };
        listenerAttributes.position = FMOD_VECTOR(attenuationPosition.x, attenuationPosition.y, -static_cast<float>(audioEngine.mWindowWidth));
        audioEngine.mStudioSystem->setListenerAttributes(0, &listenerAttributes, &attenuationPosition);

        // MASTER AND STRINGS BANK
        audioEngine.bAreMainBanksLoaded = LoadSoundBank(audioEngine.mMasterBankFile) && LoadSoundBank(audioEngine.mMasterStringsBankFile);

        return IsInitialized();
    }

    void AudioEngine::Terminate()
    {
        if (AudioEngine& audioEngine = Get(); audioEngine.mStudioSystem->isValid())
        {
            audioEngine.mStudioSystem->release();
            audioEngine.mStudioSystem = nullptr;
#if WIN32 // Refer to: https://www.fmod.com/docs/2.03/api/platforms-win.html#com
            //CoUninitialize();
#endif
        }
    }

    void AudioEngine::SetSoundBankRootDirectory(const std::string& directory)
    {
        Get().mSoundBankRootDirectory = directory;
    }

    void AudioEngine::SetMasterSoundBankFiles(const std::string& master, const std::string& strings)
    {
        Get().mMasterBankFile = master;
        Get().mMasterStringsBankFile = strings;
    }

    void AudioEngine::SetWindowSize(const unsigned int width, const unsigned int height)
    {
        Get().mWindowWidth = width;
        Get().mWindowHeight = height;
    }

    bool AudioEngine::IsInitialized()
    {
        const AudioEngine& audioEngine = Get();
        return audioEngine.mStudioSystem && audioEngine.mStudioSystem->isValid() && audioEngine.bAreMainBanksLoaded;
    }

    void AudioEngine::Update()
    {
        if (!IsInitialized()) { return; }
        Get().mStudioSystem->update();
    }

    bool AudioEngine::LoadSoundBank(const std::string& filePath, AudioBank*& outBankPtr)
    {
        const AudioEngine& audioEngine = Get();
        if (!audioEngine.mStudioSystem->isValid()) { return false; }

        const std::string fullBankPath = audioEngine.mSoundBankRootDirectory + filePath;
        const FMOD_RESULT Result = audioEngine.mStudioSystem->loadBankFile(fullBankPath.c_str(),
            FMOD_STUDIO_LOAD_BANK_NORMAL, &outBankPtr);

        return Result == FMOD_OK;
    }

    bool AudioEngine::LoadSoundBank(const std::string &filePath)
    {
        AudioBank* bank;
        return LoadSoundBank(filePath, bank);
    }

    AudioInstance* AudioEngine::PlayEvent(const std::string& studioPath, const bool autoStart, const bool autoRelease)
    {
        if (!IsInitialized()) { return nullptr; }

        AudioDescription* description = nullptr;
        AudioInstance* instance = nullptr;

        if (Get().mStudioSystem->getEvent(studioPath.c_str(), &description) == FMOD_OK)
        {
            description->createInstance(&instance);

            if (autoStart)
            {
                instance->start();
            }
            if (autoStart && autoRelease)
            {
                instance->release();
            }
        }
        return instance;
    }

    AudioInstance* AudioEngine::PlayEventAtLocation(const std::string& studioPath,
        const AudioVector2D& Location, const bool autoStart, const bool autoRelease)
    {
        if (AudioInstance* instance = PlayEvent(studioPath, false, false))
        {
            const auto [x, y] = Vector2FlipYAxis(Location);

            FMOD_3D_ATTRIBUTES attributes;
            attributes.position.x = x;
            attributes.position.y = y;
            attributes.position.z = 0.f;
            instance->set3DAttributes(&attributes);

            if (autoStart)
            {
                instance->start();
            }
            if (autoStart && autoRelease)
            {
                instance->release();
            }

            return instance;
        }
        return nullptr;
    }

    bool AudioEngine::StopAllEventsInBus(const std::string &studioPath, const bool allowFadeOut)
    {
        if (!IsInitialized()) { return false; }

        AudioBus* bus = nullptr;
        if (Get().mStudioSystem->getBus(studioPath.c_str(), &bus) != FMOD_OK)
        {
            return false;
        }

        const FMOD_STUDIO_STOP_MODE stopMode = allowFadeOut ? FMOD_STUDIO_STOP_ALLOWFADEOUT : FMOD_STUDIO_STOP_IMMEDIATE;
        const FMOD_RESULT result = bus->stopAllEvents(stopMode);

        return result == FMOD_OK;
    }

    bool AudioEngine::PauseAllEventsInBus(const std::string& studioPath, const bool bPaused)
    {
        if (!IsInitialized()) { return false; }

        AudioBus* bus = nullptr;
        if (Get().mStudioSystem->getBus(studioPath.c_str(), &bus) != FMOD_OK)
        {
            return false;
        }

        const FMOD_RESULT result = bus->setPaused(bPaused);
        return result == FMOD_OK;
    }

    bool AudioEngine::SetGlobalParameterByNameWithLabel(const std::string& name, const std::string& label)
    {
        if (!IsInitialized()) { return false; }

        const FMOD_RESULT result = Get().mStudioSystem->setParameterByNameWithLabel(name.c_str(), label.c_str());
        return result == FMOD_OK;
    }

    bool AudioEngine::SetGlobalParameterByName(const std::string &name, const float value)
    {
        if (!IsInitialized()) { return false; }

        const FMOD_RESULT result = Get().mStudioSystem->setParameterByName(name.c_str(), value);
        return result == FMOD_OK;
    }

    AudioVector2D AudioEngine::Vector2FlipYAxis(const AudioVector2D location)
    {
        return AudioVector2D(location.x, static_cast<float>(Get().mWindowHeight) - location.y);
    }
}
