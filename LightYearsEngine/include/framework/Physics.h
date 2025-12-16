#ifndef ENGINE_PHYSICS_H
#define ENGINE_PHYSICS_H

#include <box2d/box2d.h>

#include "Actor.h"
#include "Core.h"

namespace ly
{
    /**/
    class PhysicsContactListener final : public b2ContactListener
    {
    public:
        void BeginContact(b2Contact* contact) override;
        void EndContact(b2Contact* contact) override;
    };

    class Physics
    {
    public:
        static Physics& Get();

        void Tick(float deltaTime);

        [[nodiscard]] float GetPhysicsScale() const { return mPhysicsScale; }

        b2Body* AddListener(const Actor* listener);
        void RemoveListener(b2Body* mPhysicsBodyID);

        static void Cleanup();

    protected:
        Physics();

    private:
        static Unique<Physics> mPhysics;
        Set<b2Body*> mListenersPendingRemoval;

        b2World mPhysicsWorld;
        PhysicsContactListener mContactListener;

        b2Vec2 mGravity = b2Vec2(0, 0); // No Gravity
        int mVelocityIterations;
        int mPositionIterations;

        float mPhysicsScale;
        int mSubStepCount;

        void ProcessAllListenersPendingRemoval();
    };
}
#endif
