#include <rypch.h>
#include "MeshStatic.h"

#include <Rynex/Renderer/Rendering/Render3D/Renderer3D.h>
#include <Rynex/Core/Application.h>

namespace Rynex {

	const UUID& MeshStatic::SingleObjectMeshData::GetHandle() const
	{
		RY_CORE_ASSERT(nullptr != m_MeshSingle, "Nullptr Created Object!");
		return m_MeshSingle->m_Handle;
	}

	const Mesh::PerDrawObject& MeshStatic::SingleObjectMeshData::GetShadePerDrawObjectIndrect() const
	{
		RY_CORE_ASSERT(nullptr != m_MeshSingle, "Nullptr Created Object!");
		return m_MeshSingle->GetShadePerDrawObjectIndirect();
	}

	const Mesh::PerDrawObject& MeshStatic::SingleObjectMeshData::GetDepthPerDrawObjectIndrect() const
	{
		RY_CORE_ASSERT(nullptr != m_MeshSingle, "Nullptr Created Object!");
		return m_MeshSingle->GetDepthPerDrawObjectIndirect();
	}

	MeshStatic::MeshStatic()
		: m_SingleObjectDataVec()
		, m_VertexBufferSlotArrayVec()
		, m_ShadeIABvec()
		, m_DepthIABvec()
		, m_Source()
		, m_Change(false)
	{
	}

	MeshStatic::MeshStatic(const Shared<MeshSource>& source, const std::vector<SingleObjectMeshData>& singleMeshDatas)
		: m_SingleObjectDataVec(singleMeshDatas)
		, m_VertexBufferSlotArrayVec(source->GetVertexBufferVecConst())
		, m_ShadeIABvec(source->GetShadeIndexBufferVecConst())
		, m_DepthIABvec(source->GetDepthIndexBufferVecConst())
		, m_Source(source)
		, m_Change(false)
	{
		Generator();
	}

	MeshStatic::MeshStatic(const Shared<MeshSource>& source)
		: m_SingleObjectDataVec()
		, m_VertexBufferSlotArrayVec(source->GetVertexBufferVecConst())
		, m_ShadeIABvec(source->GetShadeIndexBufferVecConst())
		, m_DepthIABvec(source->GetDepthIndexBufferVecConst())
		, m_Source(source)
		, m_Change(false)
	{
		Generator();
	}


	MeshStatic::~MeshStatic()
	{
		Cear();
	}

	void MeshStatic::GenarteBuffer(Shared<StorageBuffer>& buffer, std::vector<glm::mat4>& globleChildrenMat, const glm::mat4& globleMat) const
	{
		globleChildrenMat.reserve(m_SingleObjectDataVec.size());
		for (const SingleObjectMeshData& meshSingle : m_SingleObjectDataVec)
		{
			const glm::mat4& matL = meshSingle.m_LocaleCildrenMatrix;
			globleChildrenMat.emplace_back<glm::mat4>(glm::mat4{ globleMat * matL });
		}
		buffer = StorageBuffer::Create(globleChildrenMat.data(), globleChildrenMat.size() * sizeof(glm::mat4), BufferFlag::Dynamic);
	}

	void MeshStatic::UpdateOffsetData(uint32_t curentOffset,uint32_t offset, uint32_t size, uint32_t steps, std::vector<int>& offsetData) const
	{
		uint32_t sizeChi = m_SingleObjectDataVec.size();
		RY_CORE_ASSERT(size == sizeChi);

		int givenSize = static_cast<int>(offsetData.size()) - static_cast<int>(offset);
		if (givenSize <= static_cast<int>(size))
		{
			uint32_t resizeSize = (offset) + (size * steps);
			RY_CORE_WARN("Need Resizeing Offset Vector to {}", resizeSize);
			offsetData.resize(resizeSize);
		}

		int* it = offsetData.data() + offset;
		for (const SingleObjectMeshData& meshSingle : m_SingleObjectDataVec)
		{
			const Mesh::PerDrawObject& drawIndrect = meshSingle.m_MeshSingle->GetShadePerDrawObjectIndirect();
			const uint32_t& instaencesCount = drawIndrect.m_InstancesCount;
			*it = curentOffset; 
			curentOffset += instaencesCount * steps;
			it++;
		}
	}

	void MeshStatic::AddMeshHandles(std::vector<UUID>& handles, const std::vector<uint32_t>& MeshIndicices) const
	{
	}

	void MeshStatic::AddMeshMateriels(std::vector<Shared<Material>>& materiels, const std::vector<uint32_t>& MeshIndicices) const
	{
	}

	void MeshStatic::AddMeshPerDrawObject(std::vector<Mesh::PerDrawObject>& perDrawObjects, const std::vector<uint32_t>& MeshIndicices) const
	{
	}

	void MeshStatic::AddMeshLocaleChildrensMatrices(std::vector<glm::mat4>& matrices, const std::vector<uint32_t>& MeshIndicices) const
	{
	}

	void MeshStatic::Generator()
	{
		DestroyPackeges();
		GenarteMeshDataVec();
	}

	void MeshStatic::SetupDepthVAA()
	{
		Shared<MeshSource> source = m_Source.lock();
		RY_CORE_ASSERT(source != nullptr);
		m_DepthIABvec = source->GetDepthIndexBufferVecConst();
	}

	void MeshStatic::SetupShadeVAA()
	{
		Shared<MeshSource> source = m_Source.lock();
		RY_CORE_ASSERT(source != nullptr);
		m_ShadeIABvec = source->GetShadeIndexBufferVecConst();
	}

	void MeshStatic::SetDefaultMateriel(SingleObjectMeshData& singleMeshData, MapVector<UUID, MaterielShaderData>& defaultMaterielMap)
	{
		const Shared<Material>& materiel = singleMeshData.m_Material;
		singleMeshData.LocaleIndexMateriel = Material::SetupMaterielObjectMapVector<UUID, MaterielShaderData>(materiel, defaultMaterielMap, m_BindlesAlbedoTextureArray);
	}

	void MeshStatic::SetOffsetObject(const SingleObjectMeshData& singleMeshData, MapVector<UUID, int>& offsetObjectMap, int& offsetValue)
	{
		const UUID& meshHandle = singleMeshData.m_MeshSingle->m_Handle;
		if (!offsetObjectMap.HasKey(meshHandle))
		{
			int size = 0;
			offsetObjectMap.AddData(meshHandle, size);
		}
		else
		{
			int& offsetValueRef = offsetObjectMap.GetDataFromKey(meshHandle);
			offsetValueRef++;
		}
	}

	void MeshStatic::SetDrawObject(const SingleObjectMeshData& singleMeshData, MapVector<UUID, Mesh::PerDrawObject>& drawObjectMap)
	{
		const UUID& meshHandle = singleMeshData.m_MeshSingle->m_Handle;
		if (!drawObjectMap.HasKey(meshHandle))
		{
			const Mesh::PerDrawObject& cmd = singleMeshData.GetShadePerDrawObjectIndrect();
			
			Mesh::PerDrawObject& cmdRef = drawObjectMap.AddData(meshHandle, cmd);
			cmdRef.m_InstancesCount = 1;
		}
		else
		{
			Mesh::PerDrawObject& cmdRef = drawObjectMap.GetKeyData(meshHandle);
			cmdRef.m_InstancesCount++;
		}
	}

	void MeshStatic::SetubeOffsetObjectsPackage(MapVector<UUID, int>& offsetObjectMap)
	{
		int offset = 0;
		for (int& offsetRef : offsetObjectMap)
		{
			int copyoffset = offset + offsetRef;
			offsetRef = offset;
			offset = copyoffset + 1;
		}
		std::vector<int>& vecOffsetObject = offsetObjectMap.GetVector();

		uint32_t count = vecOffsetObject.size();
		uint32_t byteSize = count * sizeof(int);
		const void* dataPtr = vecOffsetObject.data();

	}
#if 0
	void MeshStatic::SetubeDefaultMaterialPackage(MapVector<UUID, MaterielShaderData>& defaultMaterielMap)
	{
		std::vector<MaterielShaderData>& vecDefaultMateriel = defaultMaterielMap.GetVector();

		uint32_t count = vecDefaultMateriel.size();
		uint32_t byteSize = count * sizeof(MaterielShaderData);
		const void* dataPtr = vecDefaultMateriel.data();

		Ref<StorageBuffer> materielBuffer = StorageBuffer::Create(dataPtr, byteSize, BufferFlag::None);
		m_DefaultMaterialPackage = CreateRef<DefaultMaterial::PackageArrayDynamic>(materielBuffer, vecDefaultMateriel);
	}
#endif
	void MeshStatic::SetubePerDrawObjectPackage(MapVector<UUID, Mesh::PerDrawObject>& drawObjectMap)
	{
		std::vector<Mesh::PerDrawObject>& vecDrawObjectMap = drawObjectMap.GetVector();

		uint32_t count = vecDrawObjectMap.size();
		uint32_t byteSize = count * sizeof(Mesh::PerDrawObject);
		const void* dataPtr = vecDrawObjectMap.data();

	}

	void MeshStatic::DestroyPackeges()
	{
		RY_DESTROY_REF(m_BindlesAlbedoTextureArray);
#if 0
		RY_DESTROY_REF(m_DefaultMaterialPackage);
#endif
	}

	void MeshStatic::Create(const Shared<MeshSource>& source, const std::vector<SingleObjectMeshData>& singleMeshDatas)
	{
		m_SingleObjectDataVec = singleMeshDatas;
		m_VertexBufferSlotArrayVec = source->GetVertexBufferVecConst();
		m_ShadeIABvec = source->GetShadeIndexBufferVecConst();
		m_DepthIABvec = source->GetDepthIndexBufferVecConst();
		m_Source = source;
		
	}

	void MeshStatic::Cear()
	{
		m_VertexBufferSlotArrayVec.clear();
		m_ShadeIABvec.clear();
		m_DepthIABvec.clear();
		uint32_t i = 0;
		for (SingleObjectMeshData& meshData : m_SingleObjectDataVec)
		{
			RY_DESTROY_REF(meshData.m_Material);
			i++;
		}
		m_SingleObjectDataVec.clear();

		DestroyPackeges();

	}

	void MeshStatic::GenarteMeshDataVec()
	{
		Shared<MeshSource> source = m_Source.lock();
		RY_CORE_ASSERT(source != nullptr);

		glm::mat4 matrix = glm::mat4(1.0f);
		const MeshSource::EntityNodes& sourceNodes = source->GetNodes();
		GenartaSingleMeshVecItrativ(sourceNodes, matrix);
	}

	void MeshStatic::GenartaSingleMeshVecItrativ(const MeshSource::EntityNodes& sourceNodes, const glm::mat4& parentMatrix)
	{
		Shared<MeshSource> source = m_Source.lock();
		RY_CORE_ASSERT(source != nullptr);

		const std::vector<MeshSource::EntityNodes>& childrens = sourceNodes.m_Childrens;
		glm::mat4 globleMatrix = parentMatrix * sourceNodes.m_Matrics;
		const std::string& nameNode = sourceNodes.m_NodeName;
		const std::vector<MeshSource::SourceMesh>& sourceMeshesVec = source->GetMeshSourcesConst();
		const std::vector<Shared<MeshSingle>>& singleMeshVec = source->GetMeshSingleVecConst();
		const std::vector<Shared<Material>>& materielVec = source->GetMaterialsVecConst();


		for (const uint32_t& meshIndex : sourceNodes.m_ObjectMeshIndexVec)
		{
			const MeshSource::SourceMesh& meshSource = sourceMeshesVec.at(meshIndex);
			uint32_t indexMateriel = meshSource.m_MaterielIndex;
			uint32_t meshDataIndex = meshSource.m_MeshDataIndex;
			RY_CORE_ASSERT(meshIndex == meshSource.m_MeshIndex, "Index Are not expected equal!");

			const Shared<Material>& materiel = materielVec.at(indexMateriel);
			const Shared<MeshSingle>& meshSingle = singleMeshVec.at(meshDataIndex);
			m_SingleObjectDataVec.emplace_back(meshSingle, materiel, globleMatrix, nameNode, meshDataIndex, indexMateriel);
		}
		for (const MeshSource::EntityNodes& node : childrens)
		{
			GenartaSingleMeshVecItrativ(node, globleMatrix);
		}
	}

	template<typename T, typename N>
	void MeshStatic::SetMeshData(const SingleObjectMeshData& singleMeshData, MapVector<T, N>& map)
	{
		static_assert(false);
	}

	template<>
	void MeshStatic::SetMeshData<UUID, MaterielShaderData>(const SingleObjectMeshData& singleMeshData, MapVector<UUID, MaterielShaderData>& defaultMaterielMap)
	{
		const Shared<Material>& materiel = singleMeshData.m_Material;
		Material::SetupMaterielObjectMapVector<UUID, MaterielShaderData>(materiel, defaultMaterielMap, m_BindlesAlbedoTextureArray);
	}

	void MeshStatic::UpdateBuffer(Shared<StorageBuffer>& buffer, std::vector<glm::mat4>& globleChildrenMat, const glm::mat4& globleMat) const
	{
		globleChildrenMat.clear();
		for (const SingleObjectMeshData& meshSingle : m_SingleObjectDataVec)
		{
			const glm::mat4& matL = meshSingle.m_LocaleCildrenMatrix;
			globleChildrenMat.emplace_back<glm::mat4>(glm::mat4{ globleMat * matL });
		}
		buffer->SetData(globleChildrenMat.data(), globleChildrenMat.size() * sizeof(glm::mat4));
	}


    const MeshStatic::SingleObjectMeshData& MeshStatic::GetSingleObjectData(const uint32_t index) const
    {
	    const uint32_t count = m_SingleObjectDataVec.size();
	    RY_CORE_ASSERT(index < count, "Buffer Overflow: index = {} / size = {}", index, count);
	    return m_SingleObjectDataVec.at(index);
    }

	void MeshStatic::UpdateData(uint32_t offset, uint32_t size, uint32_t steps, std::vector<glm::mat4>& globleChildrenMat, const glm::mat4& loaleMat) const
	{
		uint32_t sizeChi = m_SingleObjectDataVec.size();
		RY_CORE_ASSERT(size == sizeChi);
		
		int32_t givenSize = static_cast<int32_t>(globleChildrenMat.size()) - static_cast<int32_t>(offset);
		if (givenSize <= static_cast<int32_t>(size))
		{
			uint32_t resizeSize = (offset) + (size * steps);
			RY_CORE_WARN("Need resizing vector to {}", resizeSize);
			globleChildrenMat.resize(resizeSize);
		}

		glm::mat4* it = globleChildrenMat.data() + offset;

		for (const SingleObjectMeshData& meshSingle : m_SingleObjectDataVec)
		{
			const glm::mat4& matL = meshSingle.m_LocaleCildrenMatrix;
			*it = glm::mat4{ loaleMat * matL };
			it += steps;
		}
	}	

	

}