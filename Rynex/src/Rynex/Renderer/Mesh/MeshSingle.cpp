#include <rypch.h>
#include "MeshSingle.h"
#include <Rynex/Renderer/Mesh/MeshSource.h>
#include <Rynex/Asset/Base/AssetManager.h>

namespace Rynex {

	MeshSingle::MeshSingle(uint32_t modelLocaleIndex, const UUID& handle, const UUID& sourceHandle)
		: Mesh(handle)
		, m_Name("")
		, m_ModelLocaleIndex(modelLocaleIndex)
	{
		m_Source = AssetManager::GetAsset<MeshSource>(sourceHandle);
		SetupFromSource();
	}

	MeshSingle::MeshSingle(uint32_t modelLocaleIndex, const UUID& handle, const UUID& sourceHandle, const std::string& name, const BoundingVolume& volume)
		: Mesh(handle)
		, m_Name(name)
		, m_Bounding(volume)
		, m_ModelLocaleIndex(modelLocaleIndex)
	{
		m_Source = AssetManager::GetAsset<MeshSource>(sourceHandle);
		SetupFromSource();
	}



	MeshSingle::~MeshSingle()
	{
		Destroy();
	}

    const Shared<VertexBuffer>& MeshSingle::GetVertexAttributeBuffer(const uint32_t index) const
	{
	    RY_CORE_ASSERT(index < m_VertexBufferSlotArray.size(), "VertexAttributeBuffer Slot are hard defined to a size of {}", m_VertexBufferSlotArray.size());
	    return m_VertexBufferSlotArray.at(index);
	}


    bool MeshSingle::IsViewFrustum(const glm::mat4& model, const glm::mat4& viewProjection)
	{
		glm::mat4 mvp = viewProjection * model;
		const AABB& aabb = m_Bounding.GetAABB();
		bool isInsideViewFustrum = IsAABBInsideFrustum(mvp, aabb);
		return isInsideViewFustrum;
	}

	

	void MeshSingle::ExtractFrustum(const glm::mat4& m, glm::vec4 planes[6])
	{
		glm::mat4 mTranspose = glm::transpose(m);
		for(int i = 0; i < 6; i+=2)
		{
			int indexPlaneGroup = i;
			CaculateCorectViewFustremPlane(m, mTranspose, i, &planes[indexPlaneGroup]);
		}
	}

	bool MeshSingle::IsNotPointInViewFrustum(glm::vec3 max, glm::vec3 min, const glm::vec4& planeSide)
	{
		glm::vec3 postion(
			planeSide.x < 0.0f ? max.x : min.x,
			planeSide.y < 0.0f ? max.y : min.y,
			planeSide.z < 0.0f ? max.z : min.z
		);
		glm::vec3 plane3(planeSide);

		float dotProduct = glm::dot(plane3, postion);
		dotProduct += planeSide.w;

		bool isInsideViewFustrem = dotProduct >= 0.0f;
		
		return isInsideViewFustrem;
	}

	bool MeshSingle::IsAABBInsideFrustum(const glm::mat4& model, const AABB& box, const glm::mat4& viewProjtion)
	{
		glm::vec4 planes[6];
		ExtractFrustum(viewProjtion, planes);
		glm::vec4 max = model * glm::vec4(box.m_Max, 1.0f);
		glm::vec4 min = model * glm::vec4(box.m_Min, 1.0f);
		for (const glm::vec4& p : planes)
		{
			if (IsNotPointInViewFrustum(max, min, p))
				return true;
		}
		return false;
	}

	bool MeshSingle::IsAABBInsideFrustum(const glm::mat4& m, const AABB& box)
	{
		if (box.m_Max == glm::vec3(0.0f) && box.m_Min == glm::vec3(0.0f))
			return true;

		glm::vec4 planes[6];
		ExtractFrustum(m, planes);
		
		glm::vec4 max = glm::vec4(box.m_Max, 1.0f);
		glm::vec4 min = glm::vec4(box.m_Min, 1.0f);
		
		for (const glm::vec4& p : planes)
		{
			glm::vec4 postion(
				p.x < 0.0f ? max.x : min.x,
				p.y < 0.0f ? max.y : min.y,
				p.z < 0.0f ? max.z : min.z,
				1.0f
			);
			glm::vec4 postionClip = m * postion;
			bool checkX = (-postionClip.w <= postionClip.x) && (postionClip.x <= postionClip.w);
			bool checkY = (-postionClip.w <= postionClip.y) && (postionClip.y <= postionClip.w);
			bool checkZ = (-postionClip.w <= postionClip.z) && (postionClip.z <= postionClip.w);
			bool check = checkX || checkY || checkZ;
			if (check)
				return true;
		}
		return false;
	}

	glm::vec4 MeshSingle::CalculatePlaneViewFrustumPlaneNormelize(const glm::vec3& normale, float constant)
	{
		float normleLength = glm::length(normale);
		float inverseNormalLength = 1.0f / normleLength;

		glm::vec3 normaleV = normale * inverseNormalLength;
		float constatntV = constant * inverseNormalLength;

		glm::vec4 plane = glm::vec4(normaleV, constatntV);
		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlane0(const glm::mat4& viewProj)
	{
		glm::vec3 normle = glm::vec3(
			viewProj[0][3] - viewProj[0][0],
			viewProj[1][3] - viewProj[1][0],
			viewProj[2][3] - viewProj[2][0]
		);
		float constatnt = viewProj[3][3] - viewProj[3][0];
		glm::vec4 plane = CalculatePlaneViewFrustumPlaneNormelize(normle, constatnt);
		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlane1(const glm::mat4& viewProj)
	{
		glm::vec3 normle = glm::vec3(
			viewProj[0][3] + viewProj[0][0],
			viewProj[1][3] + viewProj[1][0],
			viewProj[2][3] + viewProj[2][0]
		);
		float constatnt = viewProj[3][3] - viewProj[3][0];
		glm::vec4 plane = CalculatePlaneViewFrustumPlaneNormelize(normle, constatnt);
		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlane2(const glm::mat4& viewProj)
	{
		glm::vec3 normle = glm::vec3(
			viewProj[0][3] + viewProj[0][1],
			viewProj[1][3] + viewProj[1][1],
			viewProj[2][3] + viewProj[2][1]
		);
		float constatnt = viewProj[3][3] - viewProj[3][1];
		glm::vec4 plane = CalculatePlaneViewFrustumPlaneNormelize(normle, constatnt);

		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlane3(const glm::mat4& viewProj)
	{
		glm::vec3 normle = glm::vec3(
			viewProj[0][3] - viewProj[0][1],
			viewProj[1][3] - viewProj[1][1],
			viewProj[2][3] - viewProj[2][1]
		);
		float constatnt = viewProj[3][3] - viewProj[3][1];
		glm::vec4 plane = CalculatePlaneViewFrustumPlaneNormelize(normle, constatnt);

		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlane4(const glm::mat4& viewProj)
	{
		glm::vec3 normle = glm::vec3(
			viewProj[0][3] - viewProj[0][2],
			viewProj[1][3] - viewProj[1][2],
			viewProj[2][3] - viewProj[2][2]
		);
		float constatnt = viewProj[3][3] - viewProj[3][2];
		glm::vec4 plane = CalculatePlaneViewFrustumPlaneNormelize(normle, constatnt);

		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlane5(const glm::mat4& viewProj)
	{
		glm::vec3 normle = glm::vec3(
			viewProj[0][3] + viewProj[0][2],
			viewProj[1][3] + viewProj[1][2],
			viewProj[2][3] + viewProj[2][2]
		);
		float constatnt = viewProj[3][3] + viewProj[3][2];
		glm::vec4 plane = CalculatePlaneViewFrustumPlaneNormelize(normle, constatnt);

		return plane;
	}

	void MeshSingle::CaculateCorectViewFustremPlane(const glm::mat4& m, const glm::mat4& mTranspose, int row, glm::vec4 plane[2])
	{
		const glm::vec4& m3Comume = m[3];
		const glm::vec4& mRow = mTranspose[row];

		
		plane[0] = CaculateCorectViewFustremPlaneAdd(m3Comume, mRow);
		plane[1] = CaculateCorectViewFustremPlaneSub(m3Comume, mRow);
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlaneAdd(const glm::vec4& mC, const glm::vec4& mR)
	{
		glm::vec4 plane = mC + mR;
		float aPow2 = std::powf(plane.x, 2.0f);
		float bPow2 = std::powf(plane.y, 2.0f);
		float cPow2 = std::powf(plane.z, 2.0f);
		float sum = 0.0f;

		sum += aPow2;
		sum += bPow2;
		sum += cPow2;

		float length = std::sqrtf(sum);
		plane = plane / length;
		return plane;
	}

	glm::vec4 MeshSingle::CaculateCorectViewFustremPlaneSub(const glm::vec4& mC, const glm::vec4& mR)
	{
		glm::vec4 plane = mC - mR;

		float aPow2 = std::powf(plane.x, 2.0f);
		float bPow2 = std::powf(plane.y, 2.0f);
		float cPow2 = std::powf(plane.z, 2.0f);
		float sum = 0.0f;

		sum += aPow2;
		sum += bPow2;
		sum += cPow2;

		float length = std::sqrtf(sum);
		plane = plane / length;
		return plane;
	}



	

	

	void MeshSingle::SetupFromSource()
	{
		Shared<MeshSource> source = m_Source.lock();

		if (nullptr == source)
		{
			RY_CORE_ASSERT("Not Found Source Asset!");
			return;
		}
		uint32_t count = source->m_VertexBufferAttributeVec.size();
		uint32_t i = m_ModelLocaleIndex < count ? m_ModelLocaleIndex : 0;
		RY_CORE_ASSERT(i < count || count == 1, "unexpected Source ShaderArray Count not 1 not anyhing higer then SingleMesh LocaleIndex!");
		
		m_VertexBufferSlotArray = source->GetVertexBuffer(i);
		m_ShadeVIB = source->GetShadeIndexBuffer(i);
		m_DepthVIB = source->GetDepthIndexBuffer(i);

		const std::vector<Mesh::PerDrawObject>& shadeIndrectPDOVec = source->GetPerDrawObjectsShadeVec();
		SetupPDOIndrect(shadeIndrectPDOVec, m_ShadePDOIndirect);

		const std::vector<Mesh::PerDrawObject>& depthIndrectPDOVec = source->GetPerDrawObjectsDepthVec();
		SetupPDOIndrect(depthIndrectPDOVec, m_DepthPDOIndirect);

	}

	void MeshSingle::Destroy()
	{
	    RY_DESTROY_WEAK(m_Source);

        for (Shared<VertexBuffer>& vertexBuffer : m_VertexBufferSlotArray)
        {
            RY_DESTROY_REF(vertexBuffer);
        }

		RY_DESTROY_REF(m_ShadeVIB);
		RY_DESTROY_REF(m_DepthVIB);
	}

	void MeshSingle::SetupPDOIndrect(const std::vector<Mesh::PerDrawObject>& indrectPDOVec, Mesh::PerDrawObject& pdoIndrect) const
	{
		const Mesh::PerDrawObject& indrectPDO = indrectPDOVec.at(m_ModelLocaleIndex);

		pdoIndrect.m_IndexCount = indrectPDO.m_IndexCount;
		pdoIndrect.m_InstancesCount = 1;
		pdoIndrect.m_FirstIndex = indrectPDO.m_FirstIndex;
		pdoIndrect.m_BaseVertex = indrectPDO.m_BaseVertex;
		pdoIndrect.m_BaseInstance = 0;
	}


	bool SingleMeshObject::operator==(const SingleMeshObject& object) const
	{
		bool resultMateriel = object.m_Material == this->m_Material;
		bool resultMesh = object.m_MeshSingle == this->m_MeshSingle;

		return resultMateriel && resultMesh;
	}

	bool SingleMeshObject::operator!=(const SingleMeshObject& object) const
	{
		bool resultMateriel = object.m_Material != this->m_Material;
		bool resultMesh = object.m_MeshSingle != this->m_MeshSingle;

		return resultMateriel || resultMesh;
	}

	uint64_t SingleMeshObject::GetUUID() const
	{
		uint64_t hashMateriel = std::hash<Shared<Material>>{}(m_Material);
		uint64_t hashMesh = std::hash<Shared<MeshSingle>>{}(m_MeshSingle);
		uint64_t hash = hashMateriel ^ (hashMesh << 1);
		return hash;
	}
}
