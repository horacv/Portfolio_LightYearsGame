#ifndef ENGINE_OBJECT_H
#define ENGINE_OBJECT_H

#include "Core.h"
#include "Delegate.h"

namespace ly
{
    /**/
    class Object : public std::enable_shared_from_this<Object>
    {
    public:
        explicit Object();
        virtual ~Object() = default;

        virtual void Destroy();
        bool IsPendingDestroy() const { return mIsPendingDestroy; }

        Weak<Object> GetWeakPtr() { return weak_from_this(); }
        unsigned int GetUniqueID() const { return mUniqueID; }

        Delegate<Object*> onDestroy;

    private:
        unsigned int mUniqueID;
        bool mIsPendingDestroy;

        static unsigned int uniqueIDCounter;
        static unsigned int GetNextUniqueID();
    };
}
#endif
