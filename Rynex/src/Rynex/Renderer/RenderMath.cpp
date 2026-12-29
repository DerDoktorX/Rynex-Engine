// RenderMath created in Project Rynex-Rendering on 01/11/2026.
#include <rypch.h>
#include "RenderMath.h"

#include <array>
#include <glm/gtx/transform.hpp>

namespace Rynex::Math {
    glm::mat4 ComputePSMMatrix(const glm::mat4& cameraView, const glm::mat4& cameraProjection, const glm::vec3& lightDirWorld)
    {
        // 1. Matrix for world -> post-perspectivistic room
        glm::mat4 cameraMatrix = cameraProjection * cameraView;

        // 2. Directional light in post-perspectivistic room
        //    Directional light: Choose a point far away from the light direction.

        glm::vec3 lightPosWorld = glm::vec3(0.0f) - lightDirWorld * 1000.0f; // or camPos - lightDir * large
        glm::vec4 lightPosPost = cameraMatrix * glm::vec4(lightPosWorld, 1.0f);
        //    In case w < 0 (behind the camera), Handle signs separately (simplified here)
        constexpr float wMinValue = 0.0000001f;
        if (lightPosPost.w <= 0.0f)
            lightPosPost.w = wMinValue;

        lightPosPost /= lightPosPost.w; // perspectival Division -> NDC-Room

        // 3. Look directional: center off the Unit cube.
        glm::vec3 centerPost{0.0f, 0.0f, 0.0f };
		glm::vec3 upPost{0.0f, 1.0f, 0.0f};

		glm::mat4 lightViewPost = glm::lookAt(glm::vec3(lightPosPost), centerPost, upPost);

		// 4. All 8 corners from the Camera-NDC-Cube im post-perspective. Light room
		std::array<glm::vec4, 8> corners{
			glm::vec4{ -1.0f,-1.0f,-1.0f,1.0f },
            glm::vec4{  1.0f,-1.0f,-1.0f,1.0f },
            glm::vec4{ -1.0f, 1.0f,-1.0f,1.0f },
            glm::vec4{  1.0f, 1.0f,-1.0f,1.0f },
			glm::vec4{ -1.0f,-1.0f, 1.0f,1.0f },
            glm::vec4{  1.0f,-1.0f, 1.0f,1.0f },
            glm::vec4{ -1.0f, 1.0f, 1.0f,1.0f },
            glm::vec4{  1.0f, 1.0f, 1.0f,1.0f }
		};
		glm::vec3 minCorner{ std::numeric_limits<float>::max() };
		glm::vec3 maxCorner{ -std::numeric_limits<float>::max() };
		for (auto& c : corners) {
			glm::vec4 p = lightViewPost * c;
			p /= p.w;
			minCorner = glm::min(minCorner, glm::vec3(p));
			maxCorner = glm::max(maxCorner, glm::vec3(p));
		}

		// 5. Perspective Light Projection, for cover the [minCorner, maxCorner] area.
        constexpr float nearMaxValue = 0.001f;
		float nearL = std::max(nearMaxValue, -maxCorner.z);
		float farL = -minCorner.z;
		float left = minCorner.x;
		float right = maxCorner.x;
		float bottom = minCorner.y;
		float top = maxCorner.y;

		glm::mat4 lightProjPost = glm::frustum(left, right, bottom, top, nearL, farL);

		// 6. PSM-Matrix
		return lightProjPost * lightViewPost * cameraMatrix;
	}

    glm::mat4 CalculateNormaleMatrix(const glm::mat4& transform)
    {
        const glm::mat4 transpose = glm::transpose(transform);
        const glm::mat4 transposeInverse = glm::inverse(transpose);
        return transposeInverse;
    }

    glm::vec3 CalculateDirectionVectorFromViewMatrix(const glm::mat4& viewMatrix)
    {
        glm::vec3 column2{ viewMatrix[2]  };
        column2 *= -1;
        const glm::vec3 forward {
            glm::normalize(column2)
        };

        return forward;
    }

    glm::vec3 CalculateDirectionVectorFromTransformMatrix(const glm::mat4& transformMatrix)
    {
        const glm::mat4 viewMatrix = glm::inverse(transformMatrix);
        return CalculateDirectionVectorFromViewMatrix(viewMatrix);
    }

    std::array<Plane, 6> CreateFrustum(const glm::mat4& cameraViewProjection)
    {
        std::array<Plane, 6> planeArray;
        const glm::mat4 cameraViewProjectionTranspose = glm::transpose(cameraViewProjection);
        const glm::vec4& cameraViewProjectionTranspose3Colome = cameraViewProjectionTranspose[3];


        for (int i = 0; i < 3; i++)
        {
            const int x = i * 2;
            const int y = x + 1;


            const glm::vec4& row = cameraViewProjectionTranspose[i];

            planeArray[x] = Plane::CreateViewFrustum(glm::vec4(cameraViewProjectionTranspose3Colome + row));
            planeArray[y] = Plane::CreateViewFrustum(glm::vec4(cameraViewProjectionTranspose3Colome - row));
        }
        return planeArray;
    }

    bool IsInsideViewFrustum(const std::array<Plane, 6>& frustum, const AABB& aabb, const glm::mat4& modelMatrix)
    {
        AABB globalAABB;
        globalAABB.m_Max = glm::vec3(modelMatrix * glm::vec4(aabb.m_Max, 1.0f));
        globalAABB.m_Min = glm::vec3(modelMatrix * glm::vec4(aabb.m_Min, 1.0f));

        for (const Plane& plane : frustum)
        {
            if (IsAABBIntersectWithePlane(globalAABB, plane))
                return true;
        }
        return false;
    }


    bool IsAABBIntersectWithePlane(const AABB& aabb, const Plane& plane)
    {
        return IsAABBIntersectWithePlane(aabb.m_Max, aabb.m_Min, plane);
    }

    bool IsAABBIntersectWithePlane(const glm::vec3& max, const glm::vec3& min, const Plane& plane)
    {
        const glm::vec3 center = (max + min) * 0.5f;
        const glm::vec3 positiveExtents = max - center;

        const glm::vec3& normale = plane.m_Normale;

        float radius = positiveExtents.x * glm::abs(normale.x);
        radius += positiveExtents.y * glm::abs(normale.y);
        radius += positiveExtents.z * glm::abs(normale.z);

        float distance = glm::dot(normale, center);
        distance -= plane.m_Constant;

        const float length = glm::abs(distance);

        return length <= radius;
    }
}
