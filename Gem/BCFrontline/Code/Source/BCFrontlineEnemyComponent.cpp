/*
 * BC Frontline simple pursuit enemy prototype.
 * Copyright (c) 2026 LocutorCM. All rights reserved.
 */
#include <BCFrontline/BCFrontlineEnemyComponent.h>
#include <BCFrontline/BCFrontlineDamageBus.h>

#include <AzCore/Component/TransformBus.h>
#include <AzCore/Math/Transform.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/std/algorithm.h>
#include <AzCore/Debug/Trace.h>

namespace BCFrontline
{
    void BCFrontlineEnemyComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serialize = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serialize->Class<BCFrontlineEnemyComponent, AZ::Component>()
                ->Version(1)
                ->Field("Player entity", &BCFrontlineEnemyComponent::m_playerEntity)
                ->Field("Move speed", &BCFrontlineEnemyComponent::m_moveSpeed)
                ->Field("Attack range", &BCFrontlineEnemyComponent::m_attackRange)
                ->Field("Attack damage", &BCFrontlineEnemyComponent::m_attackDamage)
                ->Field("Attack interval", &BCFrontlineEnemyComponent::m_attackInterval);
        }
    }

    void BCFrontlineEnemyComponent::GetProvidedServices(AZ::ComponentDescriptor::DependencyArrayType& provided)
    {
        provided.push_back(AZ_CRC_CE("BCFrontlineEnemyAIService"));
    }

    void BCFrontlineEnemyComponent::GetRequiredServices(AZ::ComponentDescriptor::DependencyArrayType& required)
    {
        required.push_back(AZ_CRC_CE("TransformService"));
    }

    void BCFrontlineEnemyComponent::Activate()
    {
        m_attackCooldown = 0.0f;
        AZ::TickBus::Handler::BusConnect();
    }

    void BCFrontlineEnemyComponent::Deactivate()
    {
        AZ::TickBus::Handler::BusDisconnect();
    }

    void BCFrontlineEnemyComponent::OnTick(float deltaTime, AZ::ScriptTimePoint)
    {
        bool isAlive = true;
        DamageRequestBus::EventResult(isAlive, GetEntityId(), &DamageRequests::IsAlive);
        if (!isAlive || !m_playerEntity.IsValid() || deltaTime <= 0.0f)
        {
            return;
        }

        AZ::Transform playerTransform = AZ::Transform::Identity();
        AZ::TransformBus::EventResult(
            playerTransform, m_playerEntity, &AZ::TransformBus::Events::GetWorldTM);

        AZ::Transform enemyTransform = AZ::Transform::Identity();
        AZ::TransformBus::EventResult(
            enemyTransform, GetEntityId(), &AZ::TransformBus::Events::GetWorldTM);

        AZ::Vector3 toPlayer = playerTransform.GetTranslation() - enemyTransform.GetTranslation();
        toPlayer.SetZ(0.0f);
        const float distance = toPlayer.GetLength();
        if (distance > m_attackRange)
        {
            toPlayer.NormalizeSafe();
            AZ::Vector3 position = enemyTransform.GetTranslation();
            position += toPlayer * m_moveSpeed * deltaTime;
            AZ::TransformBus::Event(
                GetEntityId(), &AZ::TransformBus::Events::SetWorldTranslation, position);
            m_attackCooldown = AZStd::max(0.0f, m_attackCooldown - deltaTime);
            return;
        }

        m_attackCooldown = AZStd::max(0.0f, m_attackCooldown - deltaTime);
        if (m_attackCooldown <= 0.0f)
        {
            DamageRequestBus::Event(
                m_playerEntity, &DamageRequests::ApplyDamage,
                m_attackDamage, enemyTransform.GetTranslation());
            m_attackCooldown = m_attackInterval;
            AZ_Printf("BCFrontline", "Enemy attack sent to player entity.\\n");
        }
    }
}
