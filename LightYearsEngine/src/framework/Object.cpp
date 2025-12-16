#include "framework/Object.h"

namespace ly
{
    unsigned int Object::uniqueIDCounter = 0;

    Object::Object()
    : mUniqueID(GetNextUniqueID())
    , mIsPendingDestroy(false)
    {}

    void Object::Destroy()
    {
        mIsPendingDestroy = true;
        onDestroy.Broadcast(this);
    }

    unsigned int Object::GetNextUniqueID()
    {
        return uniqueIDCounter++;
    }
}

