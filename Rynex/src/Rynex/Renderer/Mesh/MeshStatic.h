#pragma once
#include <Rynex/Renderer/Mesh/Mesh.h>
#include <Rynex/Renderer/Mesh/MeshSingle.h>
#include <Rynex/Renderer/Mesh/MeshSource.h>

#include <Rynex/Renderer/API/VertexArray.h>

#include <Rynex/Renderer/Materials/DefaultMaterial.h>



namespace Rynex {

	
	class StaticMeshSerializer;

	class RYNEX_API MeshStatic : public Mesh
	{
	public:
		struct SingleObjectMeshData : public SingleMeshObject
		{
			SingleObjectMeshData() = default;
			SingleObjectMeshData(const SingleObjectMeshData&) = default;
			SingleObjectMeshData(const Shared<MeshSingle>& meshSingle, const Shared<Material>& materiel, const glm::mat4& localeMatrix, const std::string& nodeName, uint32_t localeMeshIndex, uint32_t localeMaterielIndex)
				: SingleMeshObject(materiel, meshSingle)
				, m_LocaleCildrenMatrix(localeMatrix)
				, m_NodeName(nodeName)
				, m_LocaleIndexMesh(localeMeshIndex)
				, m_LocaleIndexMateriel(localeMaterielIndex)
			{
			}

			glm::mat4		m_LocaleCildrenMatrix;
			std::string		m_NodeName;
			uint32_t		m_LocaleIndexMesh;
			uint32_t		m_LocaleIndexMateriel;

			const UUID& GetHandle() const;
			const Mesh::PerDrawObject& GetShadePerDrawObjectIndrect() const;
			const Mesh::PerDrawObject& GetDepthPerDrawObjectIndrect() const;

			bool operator==(const SingleObjectMeshData& data) const
			{
				bool rMateriel = this->m_Material == data.m_Material;
				bool rMesh = this->m_MeshSingle == data.m_MeshSingle;
				bool rMatrix = this->m_LocaleCildrenMatrix == data.m_LocaleCildrenMatrix;
				bool rNodeName = this->m_NodeName == data.m_NodeName;
				bool rIndexMesh = this->m_LocaleIndexMesh == data.m_LocaleIndexMesh;
				bool rIndexMateriel = this->m_LocaleIndexMateriel == data.m_LocaleIndexMateriel;
				return rMateriel && rMesh && rMatrix && rNodeName && rIndexMesh && rIndexMateriel;
			}

			bool operator!=(const SingleObjectMeshData& data) const
			{
				bool rMateriel = this->m_Material == data.m_Material;
				bool rMesh = this->m_MeshSingle == data.m_MeshSingle;
				bool rMatrix = this->m_LocaleCildrenMatrix == data.m_LocaleCildrenMatrix;
				bool rNodeName = this->m_NodeName != data.m_NodeName;
				bool rIndexMesh = this->m_LocaleIndexMesh != data.m_LocaleIndexMesh;
				bool rIndexMateriel = this->m_LocaleIndexMateriel != data.m_LocaleIndexMateriel;
				return rMateriel || rMesh || rMatrix || rNodeName || rIndexMesh || rIndexMateriel;
			}
		};
	public:
		MeshStatic();
		MeshStatic(const Shared<MeshSource>& source);
		MeshStatic(const Shared<MeshSource>& source, const std::vector<SingleObjectMeshData>& singleMeshDatas);
		virtual ~MeshStatic();

		virtual Mesh::Type GetMeshType() const override { return Mesh::Type::Static; }

		bool NeedUpdating() const { return m_Change; }
		const std::vector<MeshSource::VertexBufferSlotArray>& GetVertexBufferSlotArrayVec() const { return m_VertexBufferSlotArrayVec; }
		const std::vector<Shared<IndexBuffer>>& GetShadeIndexBufferVec() const { return m_ShadeIABvec; }
		const std::vector<Shared<IndexBuffer>>& GetDepthIndexBufferVec() const { return m_DepthIABvec; }
#if 0
		const Shared<StorageBuffer>& GetDefaultMaterialBuffer() const { return m_DefaultMaterialPackage->GetBuffer(); }
#endif
		const Shared<BindlessTextureArray>& GetBindlesTexureArray() const { return m_BindlesAlbedoTextureArray; }
		const Shared<MeshSingle>& GetMeshFromObject(const uint32_t index) const { return GetSingleObjectData(index).m_MeshSingle; }
		const Shared<Material>& GetMaterialFromObject(const uint32_t index) const { return GetSingleObjectData(index).m_Material; }
		const glm::mat4& GetChildrenMatriceFromObject(const uint32_t index) const { return GetSingleObjectData(index).m_LocaleCildrenMatrix; }
		UUID GetMeshesIDFromMeshObject(const uint32_t index) const { return GetSingleObjectData(index).GetHandle(); }
	    uint32_t GetMaterialIndexFromObject(const uint32_t index) const { return GetSingleObjectData(index).m_LocaleIndexMateriel; }
	    const std::string& GetNodeName(const uint32_t index) const { return GetSingleObjectData(index).m_NodeName; }
		const DrawElementsIndirectCommand& GetPerDrawObjectFromMeshObject(const uint32_t index) const { return GetSingleObjectData(index).GetShadePerDrawObjectIndrect(); }



		uint32_t GetSingleMeshObjectCount() const { return m_SingleObjectDataVec.size(); }

		void UpdateData(uint32_t offset, uint32_t size, uint32_t steps, std::vector<glm::mat4>& globleChildrenMat, const glm::mat4& loaleMat) const;

		void UpdateBuffer(Shared<StorageBuffer>& buffer, std::vector<glm::mat4>& globleChildrenMat, const glm::mat4& loaleMat) const;
		void GenarteBuffer(Shared<StorageBuffer>& buffer, std::vector<glm::mat4>& globleChildrenMat, const glm::mat4& glloaleMatobleMat) const;
		void UpdateOffsetData(uint32_t curentOffset, uint32_t offset, uint32_t size, uint32_t steps, std::vector<int>& offsetData)const;
		void AddMeshHandles(std::vector<UUID>& handles, const std::vector<uint32_t>& MeshIndicices)const;
		void AddMeshMateriels(std::vector<Shared<Material>>& materiels, const std::vector<uint32_t>& MeshIndicices)const;
		void AddMeshPerDrawObject(std::vector<Mesh::PerDrawObject>& perDrawObjects, const std::vector<uint32_t>& MeshIndicices)const;
		void AddMeshLocaleChildrensMatrices(std::vector<glm::mat4>& matrices, const std::vector<uint32_t>& MeshIndicices)const;

		Shared<MeshSource> GetMeshSource() const
		{ 
			Shared<MeshSource> source = m_Source.lock();
			return source; 
		}
	private:
		using MaterielShaderDataMap = MapVector<UUID, MaterielShaderData>;
	    const MeshStatic::SingleObjectMeshData& GetSingleObjectData(uint32_t index) const;
	    const std::vector<MeshStatic::SingleObjectMeshData>& GetSingleObjectMesDataVec() const { return m_SingleObjectDataVec; }
		void Generator();

		void SetupShadeVAA();
		void SetupDepthVAA();

		void SetDefaultMateriel(SingleObjectMeshData& singleMeshData, MapVector<UUID, MaterielShaderData>& defaultMaterielMap);
		void SetOffsetObject(const SingleObjectMeshData& singleMeshData, MapVector<UUID, int>& offsetObjectMap, int&  );
		void SetDrawObject(const SingleObjectMeshData& singleMeshData, MapVector<UUID, Mesh::PerDrawObject>& drawObjectMap);
		
		void SetubeOffsetObjectsPackage(MapVector<UUID, int>& offsetObjectMap);
		void SetubeDefaultMaterialPackage(MapVector<UUID, MaterielShaderData>& defaultMaterielMap);
		void SetubePerDrawObjectPackage(MapVector<UUID, Mesh::PerDrawObject>& drawObjectMap);


		void DestroyPackeges();
		

		template<typename T, typename N>
		void SetMeshData(const SingleObjectMeshData& singleMeshData, MapVector<T, N>& map);

		void Create(const Shared<MeshSource>& source, const std::vector<SingleObjectMeshData>& singleMeshDatas);
		void Cear();
		void GenarteMeshDataVec();
		void GenartaSingleMeshVecItrativ(const MeshSource::EntityNodes& sourceNodes, const glm::mat4& parentMatrix);
	private:
		std::vector<MeshSource::VertexBufferSlotArray>	m_VertexBufferSlotArrayVec;
		std::vector<Shared<IndexBuffer>>					m_DepthIABvec;
		std::vector<Shared<IndexBuffer>>					m_ShadeIABvec;
		std::vector<SingleObjectMeshData>	m_SingleObjectDataVec;
#if 0
		Shared<DefaultMaterial::PackageArrayDynamic>	m_DefaultMaterialPackage;
#endif
		Shared<BindlessTextureArray>					m_BindlesAlbedoTextureArray;


		Weak<MeshSource>						m_Source;
		bool									m_Change;
	private:

		friend StaticMeshSerializer;
	};
}
