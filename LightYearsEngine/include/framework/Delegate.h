#ifndef ENGINE_DELEGATE_H
#define ENGINE_DELEGATE_H

#include "Core.h"

namespace ly
{
    class Object;

    /**/
    template<typename... Args>
    class Delegate
    {
    public:

#pragma region Templated function declarations

        template<typename ClassType> // Non Const
        void BindEvent(const Weak<Object>& object, void(ClassType::*memberFunction)(Args...));

        template<typename ClassType> // Const
        void BindEvent(const Weak<Object>& object, void(ClassType::*memberFunction)(Args...) const);

        void Broadcast(Args... arguments);
#pragma endregion

    private:

        List<std::function<bool(Args...)>> mCallbacks;
        Weak<Object> mOwner;
    };
}

#pragma region Templated function definitions
namespace ly
{
    template<typename... Args>
    template<typename ClassType> // Non Const
    void Delegate<Args...>::BindEvent(const Weak<Object> &object, void (ClassType::*memberFunction)(Args...))
    {
        auto InvokeFunction = [](ClassType *_object, void (ClassType::*_memberFunction)(Args...), Args &&...arguments) {
            (_object->*_memberFunction)(std::forward<Args>(arguments)...);
        };

        std::function<bool(Args...)> eventCallback = [object, memberFunction, InvokeFunction](Args... arguments) -> bool {
            if (!object.expired())
            {
                if (auto *objectPtr = static_cast<ClassType *>(object.lock().get()))
                {
                    InvokeFunction(objectPtr, memberFunction, std::forward<Args>(arguments)...);
                    return true;
                }
            }
            return false;
        };

        mCallbacks.push_back(eventCallback);
    }

    template<typename... Args>
    template<typename ClassType> // Const
    void Delegate<Args...>::BindEvent(const Weak<Object>& object, void (ClassType::*memberFunction)(Args...) const)
    {
        auto InvokeFunction = [](ClassType *_object, void (ClassType::*_memberFunction)(Args...) const, Args &&...arguments) {
            (_object->*_memberFunction)(std::forward<Args>(arguments)...);
        };

        std::function<bool(Args...)> eventCallback = [object, memberFunction, InvokeFunction](Args... arguments) -> bool {
            if (!object.expired())
            {
                if (auto *objectPtr = static_cast<ClassType *>(object.lock().get()))
                {
                    InvokeFunction(objectPtr, memberFunction, std::forward<Args>(arguments)...);
                    return true;
                }
            }
            return false;
        };

        mCallbacks.push_back(eventCallback);
    }

    template<typename ... Args>
    void Delegate<Args...>::Broadcast(Args... arguments)
    {
        for (auto iter = mCallbacks.begin(); iter != mCallbacks.end();)
        {
            if (!(*iter)(std::forward<Args>(arguments)...))
            {
                iter = mCallbacks.erase(iter);
                continue;
            }
            ++iter;
        }
    }
}
#pragma endregion

#endif
