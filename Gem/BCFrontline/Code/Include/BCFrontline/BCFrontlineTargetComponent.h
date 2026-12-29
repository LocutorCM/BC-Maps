/*
 * BC Frontline damageable target component.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#pragma once

#include <AzCore/Component/Component.h>
#include <BCFrontline/BCFrontlineDamageBus.h>

namespace BCFrontline
{
    class BCFrontlineTargetComponent final
        : public AZ::Component
        , private DamageRequestBus::Handler
    {
    public:
        AZ_COMPONENT(BCFrontlineTargetComponent, "{CA2A29F7-18F0-4B4E-8F8A-98B2A8F2C331}");

        static void Reflect(AZ::ReflectContext* context);
        static void GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided);
        static void GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible);

        void Activate() override;
        void Deactivate() override;

    private:
        void ApplyDamage(float amount, const AZ::Vector3& impactPoint) override;
        bool IsAlive() const override;
        float m_maxHealth = 100.0f;
        float m_health = 100.0f;
        bool m_destroyed = false;
    };
}
