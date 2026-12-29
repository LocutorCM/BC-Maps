/*
 * BC Frontline damageable target component.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#include <BCFrontline/BCFrontlineTargetComponent.h>

#include <AzCore/Debug/Trace.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/std/algorithm.h>

namespace BCFrontline
{
    void BCFrontlineTargetComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serialize = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serialize->Class<BCFrontlineTargetComponent, AZ::Component>()
                ->Version(1)
                ->Field("Maximum health", &BCFrontlineTargetComponent::m_maxHealth);
        }
    }

    void BCFrontlineTargetComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("BCFrontlineDamageableTargetService"));
    }

    void BCFrontlineTargetComponent::GetIncompatibleServices(AZ::ComponentDescriptor::DependencyArrayType& incompatible)
    {
        incompatible.push_back(AZ_CRC_CE("BCFrontlineDamageableTargetService"));
    }

    void BCFrontlineTargetComponent::Activate()
    {
        m_health = AZStd::max(1.0f, m_maxHealth);
        m_destroyed = false;
        DamageRequestBus::Handler::BusConnect(GetEntityId());
    }

    void BCFrontlineTargetComponent::Deactivate()
    {
        DamageRequestBus::Handler::BusDisconnect();
    }

    bool BCFrontlineTargetComponent::IsAlive() const
    {
        return !m_destroyed;
    }

    void BCFrontlineTargetComponent::ApplyDamage(float amount, const AZ::Vector3& impactPoint)
    {
        AZ_UNUSED(impactPoint);
        if (m_destroyed || amount <= 0.0f)
        {
            return;
        }

        m_health = AZStd::max(0.0f, m_health - amount);
        AZ_Printf("BCFrontline", "Target %s received %.1f damage. Health %.1f / %.1f.\n",
            GetEntityId().ToString().c_str(), amount, m_health, m_maxHealth);

        if (m_health <= 0.0f)
        {
            m_destroyed = true;
            AZ_Printf("BCFrontline", "Target %s eliminated.\n", GetEntityId().ToString().c_str());
        }
    }
}
