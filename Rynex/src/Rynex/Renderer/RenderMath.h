#pragma once
#include <glm/glm.hpp>
#include <Rynex/Renderer/Objects/BoundingVolume.h>

#define RY_NOT_IMPLEMENTED_FRUSTUM_SPHERE_INTERSECTION_TEST
#define RY_NOT_IMPLEMENTED_FRUSTUM_PLANE_INTERSECTION_TEST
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

    /**
     * Create a view frustum planes from
     * @param cameraViewProjection
     * @return Planes that have shape off transformed cube. That represents the camera perspective.
     */
    std::array<Plane, 6> CreateFrustum(const glm::mat4& cameraViewProjection);

    /**
     * calculate for intersection off the frustum
     * @param frustum 6 planes that have shape off transformed cube.
     * @param aabb a aabb box that is set locale space.
     * @param modelMatrix the model matrix from bring the cube in word space.
     * @return intersaection result:
     *      @true intersection
     *      @false no intersection
     */
    bool IsInsideViewFrustum(const std::array<Plane, 6>& frustum, const AABB& aabb, const glm::mat4& modelMatrix);
    bool IsAABBIntersectWithePlane(const AABB& aabb, const Plane& plane);
    bool IsAABBIntersectWithePlane(const glm::vec3& max,const glm::vec3& min, const Plane& plane);

#ifndef RY_NOT_IMPLEMENTED_FRUSTUM_SPHERE_INTERSECTION_TEST
    /**
     * calculate for intersection off the frustum
     * @param frustum 6 planes that have shape off transformed cube.
     * @param aabb a aabb box that is set locale space.
     * @param modelMatrix the model matrix from bring the cube in word space.
     * @return intersection result:
     *      @true intersection
     *      @false no intersection
     */
    bool IsInsideViewFrustum(const std::array<Plane, 6>& frustum, const Sphere& aabb, const glm::mat4& modelMatrix);
#endif

#ifndef RY_NOT_IMPLEMENTED_FRUSTUM_PLANE_INTERSECTION_TEST
    /**
     * calculate for intersection off the frustum
     * @param frustum 6 planes that have shape off transformed cube.
     * @param plane a plane that is set locale space.
     * @param modelMatrix the model matrix from bring the plane in word space.
     * @return intersection result:
     *      @true intersection
     *      @false no intersection
     */
    bool IsInsideViewFrustum(const std::array<Plane, 6>& frustum, const Plane& plane, const glm::mat4& modelMatrix);
#endif



}
