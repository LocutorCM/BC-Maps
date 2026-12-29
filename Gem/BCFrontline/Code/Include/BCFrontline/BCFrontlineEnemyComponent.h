/*
 * BC Frontline simple pursuit enemy prototype.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>

namespace BCFrontline
{
    class BCFrontlineEnemyComponent final
        : public AZ::Component
        , private AZ::TickBus::Handler
    {
    public:
        AZ_COMPONENT(BCFrontlineEnemyComponent, "{D4B31B89-4D62-41B7-9E90-A3F6C8B6A301}");

        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required);

        void Activate() override;
        void Deactivate() override;

    private:
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;

        AZ::EntityId m_playerEntity;
        float m_moveSpeed = 2.0f;
        float m_attackRange = 1.65f;
        float m_attackDamage = 8.0f;
        float m_attackInterval = 1.25f;
        float m_attackCooldown = 0.0f;
    };
}
