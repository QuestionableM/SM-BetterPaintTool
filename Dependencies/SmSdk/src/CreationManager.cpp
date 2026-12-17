#include "SmSdk/Creation/CreationManager.hpp"
#include "SmSdk/win_include.hpp"
#include "SmSdk/offsets.hpp"
#include "SmSdk/config.hpp"

SMSDK_USE_NAMESPACE

BodyState* CreationManager::_getBodyState(const std::uint32_t uId)
{
	auto iter = m_mapBodyStates.find(uId);
	if (iter == m_mapBodyStates.end())
		return nullptr;

	return &iter->second;
}

JointState* CreationManager::_getJointState(const std::uint32_t uId)
{
	auto iter = m_mapJointStates.find(uId);
	if (iter == m_mapJointStates.end())
		return nullptr;

	return &iter->second;
}

BodyState* CreationManager::GetBodyState(const std::uint32_t uId)
{
	CreationManager* pCreationManager = CreationManager::GetInstance();
	if (!pCreationManager)
		return nullptr;

	return pCreationManager->_getBodyState(uId);
}

RigidBody* CreationManager::GetBody(const std::uint32_t uId)
{
	CreationManager* pCreationManager = CreationManager::GetInstance();
	if (!pCreationManager)
		return nullptr;

	using t_get_body = std::shared_ptr<RigidBody>* (*)(CreationManager*, std::uint32_t, bool);
	std::shared_ptr<RigidBody>* pBody = reinterpret_cast<t_get_body>(std::uintptr_t(GetModuleHandle(NULL)) + SM_FUNC_CREATION_MANAGER_GET_BODY_OFFSET)(pCreationManager, uId, false);
	return pBody ? pBody->get() : nullptr;
}

JointState* CreationManager::GetJointState(const std::uint32_t uId)
{
	CreationManager* pCreationManager = CreationManager::GetInstance();
	if (!pCreationManager)
		return nullptr;

	return pCreationManager->_getJointState(uId);
}