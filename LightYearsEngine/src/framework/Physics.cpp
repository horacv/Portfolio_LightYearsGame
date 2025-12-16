#include "framework/Physics.h"

#include "framework/MathUtility.h"

namespace ly
{
    void PhysicsContactListener::BeginContact(b2Contact* contact)
    {
        const auto ActorA = reinterpret_cast<Actor*>(contact->GetFixtureA()->GetBody()->GetUserData().pointer);
        const auto ActorB = reinterpret_cast<Actor*>(contact->GetFixtureB()->GetBody()->GetUserData().pointer);

        if (!(ActorA && ActorB))
            return;

        if (!ActorA->IsPendingDestroy())
        {
            ActorA->OnActorBeginOverlap(ActorB);
        }

        if (!ActorB->IsPendingDestroy())
        {
            ActorB->OnActorBeginOverlap(ActorA);
        }
    }

    void PhysicsContactListener::EndContact(b2Contact* contact)
    {
        Actor* ActorA = nullptr;
        Actor* ActorB = nullptr;

        if (contact->GetFixtureA() && contact->GetFixtureA()->GetBody())
        {
            ActorA = reinterpret_cast<Actor*>(contact->GetFixtureA()->GetBody()->GetUserData().pointer);
        }

        if (contact->GetFixtureB() && contact->GetFixtureB()->GetBody())
        {
            ActorB = reinterpret_cast<Actor*>(contact->GetFixtureB()->GetBody()->GetUserData().pointer);
        }

        if (!(ActorA && ActorB))
            return;

        if (!ActorA->IsPendingDestroy())
        {
            ActorA->OnActorEndOverlap(ActorB);
        }

        if (!ActorB->IsPendingDestroy())
        {
            ActorB->OnActorEndOverlap(ActorA);
        }
    }

    Unique<Physics> Physics::mPhysics(nullptr);

    Physics::Physics()
    : mPhysicsWorld(mGravity)
    , mVelocityIterations(8)
    , mPositionIterations(3)
    , mPhysicsScale(0.01f) // Reduced scale to Centimeters
    , mSubStepCount(4)
    {
        mPhysicsWorld.SetAllowSleeping(false);
        mPhysicsWorld.SetContactListener(&mContactListener);
    }

    Physics& Physics::Get()
    {
        if (!mPhysics)
        {
            mPhysics = Unique<Physics>(new Physics);
        }
        return *mPhysics;
    }

    void Physics::Tick(const float deltaTime)
    {
        ProcessAllListenersPendingRemoval();
        mPhysicsWorld.Step(deltaTime, mVelocityIterations, mPositionIterations);
    }

    b2Body* Physics::AddListener(const Actor* listener)
    {
        if (listener->IsPendingDestroy())
        {
            return nullptr;
        }

        const float bodyPositionX = listener->GetActorLocation().x * GetPhysicsScale();
        const float bodyPositionY = listener->GetActorLocation().y * GetPhysicsScale();
        const float bodyRotation = listener->GetActorRotation();
        const float bodyHalfHeight = listener->GetActorGlobalBounds().width * GetPhysicsScale() * 0.5f;
        const float bodyHalfWidth = listener->GetActorGlobalBounds().height * GetPhysicsScale() * 0.5f;

        b2BodyDef bodyDefinition;
        bodyDefinition.type = b2_dynamicBody;
        bodyDefinition.userData.pointer = reinterpret_cast<uintptr_t>(listener);
        bodyDefinition.position.Set(bodyPositionX, bodyPositionY);
        bodyDefinition.angle = RadiansToDegrees(bodyRotation);

        b2Body* body = mPhysicsWorld.CreateBody(&bodyDefinition);

        b2PolygonShape shape;
        shape.SetAsBox(bodyHalfHeight, bodyHalfWidth);

        b2FixtureDef fixtureDefinition;
        fixtureDefinition.shape = &shape;
        fixtureDefinition.density = 1.0f;
        fixtureDefinition.friction = 0.3f;
        fixtureDefinition.isSensor = true;

        body->CreateFixture(&fixtureDefinition);

        return body;
    }

    void Physics::RemoveListener(b2Body* mPhysicsBodyID)
    {
        mListenersPendingRemoval.insert(mPhysicsBodyID);
    }

    void Physics::Cleanup()
    {
        mPhysics.reset();
        mPhysics = Unique<Physics>(new Physics);
    }

    void Physics::ProcessAllListenersPendingRemoval()
    {
        for (auto iter = mListenersPendingRemoval.begin(); iter != mListenersPendingRemoval.end();)
        {
            iter.operator*()->GetUserData().pointer = 0;
            mPhysicsWorld.DestroyBody(*iter);
            ++iter;
        }
        mListenersPendingRemoval.clear();
    }
}