#include <rypch.h>
#include "EditorCamera.h"


#include <Rynex/Core/Input.h>
#include <Rynex/Core/KeyCodes.h>
#include <Rynex/Core/MouseCodes.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>
#include <Rynex/Renderer/RenderMath.h>

namespace Rynex {

	EditorCamera::EditorCamera(float fov, float aspectRatio, float nearClip, float farClip)
		: Camera(glm::perspective(glm::radians(fov), aspectRatio, nearClip, farClip))
		, m_FOV(fov)
		, m_AspectRatio(aspectRatio)
		, m_NearClip(nearClip)
		, m_FarClip(farClip)
		, m_VilocityLookAtPointMove(0.0f,0.0f,0.0f)
	{
		UpdateView();
	}

	void EditorCamera::UpdateProjection()
	{
		m_AspectRatio = m_ViewportWidth / m_ViewportHeight;
		m_Projection = glm::perspective(glm::radians(m_FOV), m_AspectRatio, m_NearClip, m_FarClip);
		UpdateCenter();
		UpdateAABB();
	}

	void EditorCamera::UpdateView()
	{
		m_Position = CalculatePosition();

		glm::quat orientation = GetOrientation();
		m_ViewMatrix = glm::translate(glm::mat4(1.0f), m_Position) * glm::toMat4(orientation);
		m_ViewMatrix = glm::inverse(m_ViewMatrix);
		UpdateCenter();
		UpdateAABB();
	}

	void EditorCamera::UpdateCenter()
	{
		m_Center = glm::vec4(0.0f, 0.0f, -(m_NearClip + m_FarClip) * 0.5, 1.f);
		
	}

	void EditorCamera::UpdateAABB()
	{
		glm::mat4 iVM = glm::inverse(m_Projection);
		m_ViewFustrum = {
			iVM * glm::vec4(-1.0f, -1.0f, -1.0f, 1.0f),
			iVM * glm::vec4(-1.0f,  1.0f, -1.0f, 1.0f),
			iVM * glm::vec4( 1.0f, -1.0f, -1.0f, 1.0f),
			iVM * glm::vec4( 1.0f,  1.0f, -1.0f, 1.0f),

			iVM * glm::vec4(-1.0f, -1.0f, 1.0f, 1.0f),
			iVM * glm::vec4(-1.0f,  1.0f, 1.0f, 1.0f),
			iVM * glm::vec4( 1.0f, -1.0f, 1.0f, 1.0f),
			iVM * glm::vec4( 1.0f,  1.0f, 1.0f, 1.0f),
		};

	}

	void EditorCamera::FreeCameraUpdate()
	{
		const glm::vec2& mouse{ Input::GetMouseX(), Input::GetMouseY() };
		glm::vec2 delta = (mouse - m_InitialMousePosition) * 0.003f;
		m_InitialMousePosition = mouse;

		if (Input::IsMouseButtonPressed(Mouse::ButtonMiddle))
			MousePan(delta);
		else if (Input::IsMouseButtonPressed(Mouse::ButtonLeft))
			MouseRotate(delta);
		else if (Input::IsMouseButtonPressed(Mouse::ButtonRight))
			MouseZoom(delta.y);
	}

	void EditorCamera::RaltiveMoveFocusePointDir(const glm::vec3& direction)
	{
		RaltiveMoveFocusePointDrag();
		const float sumVec = direction.x + direction.y + direction.z;
		if (sumVec == 0.0f)
			return;

		const float dirctionVilocityForceStrength = 1.0f;
		const float maxVilocitySpeed = 10.0f;
		const glm::vec3 dir = glm::normalize(direction);
		
		const glm::vec3 dirVilocityForce = dir * dirctionVilocityForceStrength;
		const glm::vec3 vilocity = m_VilocityLookAtPointMove + dirVilocityForce;
		const glm::vec3 vilocityDir = glm::normalize(vilocity);

		const float speedCurentDir = glm::length(vilocity);
		m_VilocityLookAtPointMove = (maxVilocitySpeed < speedCurentDir) ? (vilocityDir * maxVilocitySpeed) : vilocity;
	}

	void EditorCamera::UpdateFocusePoint(TimeStep ts)
	{
		m_FocalPoint = m_VilocityLookAtPointMove * ts.GetSecounds();
	}

	void EditorCamera::RaltiveMoveFocusePointDrag()
	{
		const float dirctionVilocityDragStrength = 0.85f;
		const float speedCurentDir = glm::length(m_VilocityLookAtPointMove);
		const float speedCurentDirtion = (speedCurentDir * dirctionVilocityDragStrength);
		// const glm::vec3 moveDirDrag = m_VilocityLookAtPointMove * speedCurentDirtion;
		m_VilocityLookAtPointMove *= speedCurentDirtion;
	}

	

	std::pair<float, float> EditorCamera::PanSpeed() const
	{
		float x = std::min(m_ViewportWidth / 1000.0f, 2.4f); // max = 2.4f
		float xFactor = 0.0366f * (x * x) - 0.1778f * x + 0.3021f;

		float y = std::min(m_ViewportHeight / 1000.0f, 2.4f); // max = 2.4f
		float yFactor = 0.0366f * (y * y) - 0.1778f * y + 0.3021f;

		return { xFactor, yFactor };
	}

	float EditorCamera::RotationSpeed() const
	{
		return 0.8f;
	}

	float EditorCamera::ZoomSpeed() const
	{
		float distance = m_Distance * 0.2f;
		distance = std::max(distance, 0.0f);
		float speed = distance * distance;
		speed = std::min(speed, 100.0f); // max speed = 100
		return speed;
	}

	void EditorCamera::OnUpdate(TimeStep ts)
	{
		if (Input::IsKeyPressed(Key::LeftAlt))
		{
			if (m_OnlyOnPressed)
				FreeCameraUpdate();
			else
				m_FreeCamerMove = m_FreeCamerMove ? false : true;
		}
		glm::vec3 forceDir = { 0.0f, 0.0f, 0.0f };

		if (Input::IsKeyPressed(Key::W))
			forceDir.x += 1.0f;
		if (Input::IsKeyPressed(Key::S))
			forceDir.x -= 1.0f;
		if (Input::IsKeyPressed(Key::D))
			forceDir.z += 1.0f;
		if (Input::IsKeyPressed(Key::A))
			forceDir.z -= 1.0f;

		if (Input::IsKeyPressed(Key::Space))
			forceDir.y += 1.0f;
		if (Input::IsKeyPressed(Key::LeftControl) && Input::IsKeyPressed(Key::RightControl))
			forceDir.y -= 1.0f;

		// RaltiveMoveFocusePointDir(forceDir);
		// UpdateFocusePoint(ts);
		if (m_FreeCamerMove)
			FreeCameraUpdate();

		UpdateView();
	}

	void EditorCamera::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<MouseSrolledEvent>(RY_BIND_EVENT_FN(EditorCamera::OnMouseScroll));

	}

	bool EditorCamera::OnMouseScroll(MouseSrolledEvent& e)
	{
		float delta = e.GetYOffset() * 0.1f;
		MouseZoom(delta);
		return false;
	}


	void EditorCamera::MousePan(const glm::vec2& delta)
	{
		auto [xSpeed, ySpeed] = PanSpeed();
		m_FocalPoint += -GetRightDirection() * delta.x * xSpeed * m_Distance;
		m_FocalPoint += GetUpDirection() * delta.y * ySpeed * m_Distance;
	}

	void EditorCamera::MouseRotate(const glm::vec2& delta)
	{
		float yawSign = GetUpDirection().y < 0 ? -1.0f : 1.0f;
		m_Yaw += yawSign * delta.x * RotationSpeed();
		m_Pitch += delta.y * RotationSpeed();
	}

	void EditorCamera::MouseZoom(float delta)
	{
		m_Distance -= delta * ZoomSpeed();
		if (m_Distance < 1.0f)
		{
			m_FocalPoint += GetForwardDirection();
			m_Distance = 1.0f;
		}
	}

	glm::vec3 EditorCamera::GetUpDirection() const
	{
		return glm::rotate(GetOrientation(), glm::vec3(0.0f, 1.0f, 0.0f));
	}

	glm::vec3 EditorCamera::GetRightDirection() const
	{
		return glm::rotate(GetOrientation(), glm::vec3(1.0f, 0.0f, 0.0f));
	}

	glm::vec3 EditorCamera::GetForwardDirection() const
	{ 
		glm::vec3 dirOrient = glm::rotate(GetOrientation(), glm::vec3(0.0f, 0.0f, -1.0f));
	    glm::vec3 forward = Math::CalculateDirectionVectorFromViewMatrix(m_ViewMatrix);
	    RY_CORE_ASSERT(forward == dirOrient, "Not froward: {} == {}", forward, dirOrient);
		return dirOrient;
	}

	glm::vec3 EditorCamera::CalculatePosition() const
	{

		glm::vec3 focusPointOffset = GetForwardDirection() * m_Distance;
		glm::vec3 cameraPosition = m_FocalPoint - focusPointOffset;
		return cameraPosition;
	}

	glm::quat EditorCamera::GetOrientation() const
	{
		return glm::quat(glm::vec3(-m_Pitch, -m_Yaw, 0.0f));
	}

	

}
