#pragma once
#include <glm/glm.hpp>
#include <Rynex/Renderer/Objects/BoundingVolume.h>


namespace Rynex::Math {
    /**
     * compute Perspective Shadow Matrix (PSM)
     * @param cameraView need camera view from the camera
     * @param cameraProjection need camera view from the camera
     * @param lightDirWorld need from the light source world direction
     * @return PSM-Matrix
     */
    glm::mat4 ComputePSMMatrix(const glm::mat4& cameraView, const glm::mat4& cameraProjection, const glm::vec3& lightDirWorld);

    /**
     * Calculate from transform/model matrix -> normale Matrix.
     * @param transform
     * @return normale matrix
     */
    glm::mat4 CalculateNormaleMatrix(const glm::mat4& transform);

    glm::vec3 CalculateDirectionVectorFromViewMatrix(const glm::mat4& viewMatrix);
    glm::vec3 CalculateDirectionVectorFromTransformMatrix(const glm::mat4& transformMatrix);
    std::array<Plane, 6> CreateFrustum(const glm::mat4& viewProj);

}
