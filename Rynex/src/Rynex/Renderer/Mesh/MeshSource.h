#pragma once
#include <Rynex/Renderer/Mesh/Mesh.h>

#include <Rynex/Renderer/API/VertexArray.h>
#include <Rynex/Renderer/Materials/Material.h>


namespace Rynex {
	

	class RYNEX_API MeshSource : public Mesh
	{
	public:
		static constexpr const char* s_VertexBufferAttributePositionName = "a_Position";
		static constexpr const char* s_VertexBufferAttributeTextureCoordName = "a_UV";
		static constexpr const char* s_VertexBufferAttributeNormaleName = "a_Normals";
	    static constexpr uint32_t s_MaxVertexBufferArraySlot = 6;

	    enum VertexBufferAttribute
	    {
	        VertexBufferAttributePosition = 0,
	        VertexBufferAttributeTextureCoord = 1,
	        VertexBufferAttributeNormale = 2
	    };
	    using VertexBufferSlotArray = std::array<Shared<VertexBuffer>, s_MaxVertexBufferArraySlot>;

	    struct VertexAttributeSlotSource
	    {
	        std::vector<Byte> m_ByteData;
	        BufferLayout m_Layout;

	        VertexAttributeSlotSource()
	            : m_ByteData()
	            , m_Layout()
	        {}
	        explicit VertexAttributeSlotSource(std::vector<Byte>&& byteData, const BufferLayout& layout)
	            : m_ByteData(std::move(byteData))
                , m_Layout(layout)
	        {
	        }

	        VertexAttributeSlotSource(const std::vector<Byte>& byteData, const BufferLayout& layout)
	            : m_ByteData(byteData)
	            , m_Layout(layout)
	        {
	        }

	        explicit VertexAttributeSlotSource(VertexAttributeSlotSource&& vertexAttributeSlotSource) noexcept
                : m_ByteData(std::move(vertexAttributeSlotSource.m_ByteData))
	            , m_Layout(vertexAttributeSlotSource.m_Layout)
	        {
	        }

	        VertexAttributeSlotSource(const VertexAttributeSlotSource& vertexAttributeSlotSource)
                : m_ByteData(vertexAttributeSlotSource.m_ByteData)
                , m_Layout(vertexAttributeSlotSource.m_Layout)
	        {
	        }

	        VertexAttributeSlotSource& operator=(VertexAttributeSlotSource&& vertexAttributeSlotSource)noexcept
	        {
	            m_ByteData = std::move(vertexAttributeSlotSource.m_ByteData);
	            m_Layout = vertexAttributeSlotSource.m_Layout;
                return *this;
	        }

	        VertexAttributeSlotSource& operator=(const VertexAttributeSlotSource& vertexAttributeSlotSource)
	        {
	            m_ByteData = vertexAttributeSlotSource.m_ByteData;
	            m_Layout = vertexAttributeSlotSource.m_Layout;
	            return *this;
	        }


	        bool Empty() const
	        {
	            return m_Layout.Empty() && m_ByteData.empty();
	        }
	    };

	    using VertexAttributeSourceSlotArray = std::array<VertexAttributeSlotSource, s_MaxVertexBufferArraySlot>;
	// public struct ----------------------------------------------------------------------------------------------------------
		struct SourceVertex 
		{
			std::vector<MeshVertices> m_MeshVertices;
			std::vector<uint32_t> m_ObjectMeshIndexVec;
		};

		struct SourceMesh
		{
			std::vector<MeshVertices> m_MeshVertices;
			std::vector<uint32_t> m_ObjectMeshIndexVec;

			uint32_t m_MaterielIndex;
			BoundingVolume m_Volume;

			std::string m_MeshName;
			uint32_t m_MeshIndex;
			uint32_t m_MeshDataIndex;
			UUID m_MeshHandle;

		};
		
		struct MaterialMesh
		{
			std::string m_NameMateriel;
			uint32_t MaterielIndex;
			std::vector<FileSystem::Path> m_TexturesMaterial;
			glm::vec4 m_BaseColor{ 1.0f, 1.0f, 1.0f, 1.0f };
		};

		struct EntityNodes
		{
			std::vector<EntityNodes> m_Childrens;
			std::string m_NodeName;
			glm::mat4 m_Matrics = glm::mat4(0.0f);
			
			// Mesh Index
			std::vector<uint32_t> m_ObjectMeshIndexVec;

			bool operator == (const EntityNodes& nodes) const
			{
				const bool resultName = this->m_NodeName == nodes.m_NodeName;
				const bool resultChildrensCount = this->m_Childrens.size() == nodes.m_Childrens.size();
				const bool resultMeshCount = this->m_ObjectMeshIndexVec.size() == nodes.m_ObjectMeshIndexVec.size();
				return resultName && resultChildrensCount && resultMeshCount;
			}
		};

		struct OptimizeMeshData
		{
			std::vector<MeshVertices> m_VerticesDataVec;
			std::vector<uint32_t> m_ShadeIndicesDataVec;
			std::vector<uint32_t> m_DepthIndicesDataVec;
		};
	// public member methode --------------------------------------------------------------------------------------------------

		MeshSource(std::vector<MeshSource::MaterialMesh>&& materiel, std::vector<MeshSource::SourceMesh>&& meshes, std::vector<MeshSource::SourceVertex>&& vertexSourceData,  EntityNodes&& nodes);
		~MeshSource();

		virtual Mesh::Type GetMeshType() const override { return Mesh::Type::Source; }

		// ---

		const std::vector<VertexBufferSlotArray>& GetVertexBufferVecConst() const { return m_VertexBufferAttributeVec; }

		const std::vector<Shared<IndexBuffer>>& GetShadeIndexBufferVecConst() const { return m_ShadeIABVec; }
		const std::vector<Shared<IndexBuffer>>& GetDepthIndexBufferVecConst() const { return m_DepthIABVec; }


		// ---

		const std::vector<Mesh::PerDrawObject>& GetPerDrawObjectsVecConst() const { return m_ShadePerDrawObjectVec; }
		const std::vector<Shared<MeshSingle>>& GetMeshSingleVecConst() const { return m_SingleMeshVec; }
		const std::vector<Shared<Material>>& GetMaterialsVecConst() const { return m_MaterialsVec; }

		const std::vector<Mesh::PerDrawObject>& GetPerDrawObjectsShadeVec() const { return GetPerDrawObjectsVecConst(); }


		const std::vector<PerDrawObject>& GetPerDrawObjectsDepthVec() const { return m_DepthPerDrawObjectVec; }
		const std::vector<Shared<MeshSingle>>& GetMeshSingleVec() const { return GetMeshSingleVecConst(); }
		const std::vector<Shared<Material>>& GetMaterialsVec() const { return GetMaterialsVecConst(); }

		const MeshSource::EntityNodes& GetNodes() const {return m_Nodes;}
		const std::vector<MeshSource::SourceMesh>& GetMeshSourcesConst() const { return m_SourceMeshes; }
		const std::vector<MeshSource::MaterialMesh>& GetMaterialsSourcesConst() const { return m_SourceMateriel; }

		const std::vector<MeshSource::SourceMesh>& GetMeshSources() const { return GetMeshSourcesConst(); }
		const std::vector<MeshSource::MaterialMesh>& GetMaterialsSources() const { return GetMaterialsSourcesConst(); }

		 void SeparateMeshes();
		 static void OptimizeMesh(std::vector<MeshVertices>& verticies, std::vector<uint32_t>& indicies, OptimizeMeshData& optMesh);
		 bool HasMeshDataGenerated();

		 void GenerateMeshDataIndividuallyBuffer();
		
		 bool IsOneToOne(Shared<MeshStatic> meshStatic) const;
		 
		 static bool CheckVertexArraysIdentical(const std::vector<MeshVertices>* aVec, const std::vector<MeshVertices>* bVec);
		 static bool CheckVertexArraysIdentical(const std::vector<uint32_t>* aVec, const std::vector<uint32_t>* bVec);

		 static uint32_t GetIndexVertexArraysIdentical(const std::vector<MeshSource::SourceVertex>& list, const std::vector<MeshVertices>* verticesVec, const std::vector<uint32_t>* indiciesVec);
	private:
		VertexBufferSlotArray& GetVertexBuffer(const uint32_t index) { return m_VertexBufferAttributeVec.at(index); }
		Shared<IndexBuffer>& GetShadeIndexBuffer(const uint32_t index) { return m_ShadeIABVec.at(index); }
		Shared<IndexBuffer>& GetDepthIndexBuffer(const uint32_t index) { return m_DepthIABVec.at(index); }


		std::vector<VertexBufferSlotArray>& GetVertexBufferVec() { return m_VertexBufferAttributeVec; }

		std::vector<Shared<IndexBuffer>>& GetShadeIndexBufferVec() { return m_ShadeIABVec; }
		std::vector<Shared<IndexBuffer>>& GetDepthIndexBufferVec() { return m_DepthIABVec; }


		std::vector<Shared<Material>>& GetMaterialsVec() { return m_MaterialsVec; }
		std::vector<PerDrawObject>& GetPerDrawObjectsShadeVec() { return m_ShadePerDrawObjectVec; }
		std::vector<PerDrawObject>& GetPerDrawObjectsDepthVec() { return m_ShadePerDrawObjectVec; }

		std::vector<Shared<MeshSingle>>& GetMeshSingleVec() { return m_SingleMeshVec; }

		const Shared<MeshStatic>& GetStaticMesh() const { return m_MeshStatic; }
		void SetStaticMesh(const Shared<MeshStatic>& staticMesh) { m_MeshStatic = staticMesh; }
	    std::vector<MeshSource::SourceMesh>& GetMeshSources() { return m_SourceMeshes; }
		void OptimizeMeshes();

		static void OptimizeMeshVec(std::vector<MeshVertices>& verticies, std::vector<uint32_t>& indicies);

		static OptimizeMeshData OptimizeMeshVec(MeshSource::SourceMesh& m);
		static OptimizeMeshData OptimizeMeshVec(MeshSource::SourceVertex& m);
		static void OptimizeMeshDuplication(OptimizeMeshData& origMesh, OptimizeMeshData& optMesh);
		static void OptimizeMeshDuplicationRemapVertexBuffer(const std::vector<MeshVertices>& origVericesVec, std::vector<MeshVertices>& optVericesVec, const std::vector<uint32_t>& remap, uint32_t optVertexCount);
		static void OptimizeMeshDuplicationRemapIndexBuffer(const std::vector<uint32_t>& origIndiciesVec, std::vector<uint32_t>& optIndiciesVec, const std::vector<uint32_t>& remap);

		static void OptimizeMeshTriangleCache(OptimizeMeshData& meshBuffers);
		static void OptimizeMeshTriangleStripsCache(OptimizeMeshData& meshBuffers);
		static void OptimizeMeshTriangleStripsGenerate(OptimizeMeshData& meshBuffers);
		static void OptimizeMeshOverdraw(OptimizeMeshData& meshBuffers, float efficiently = 1.05f);
		static void OptimizeMeshFetch(OptimizeMeshData& meshBuffers);
		static void OptimizeMeshShadow(OptimizeMeshData& meshBuffers);



		void ClearVecData();
		void ReisizeMeshVecData(uint32_t count);
		void ReisizeMaterielVecData(uint32_t count);

		void SearchInSourceDataForIdenticalVerteices();
		
		static bool IsIndexPresentInVec(const std::vector<uint32_t>& indexVec, uint32_t index);
	private:
		std::vector<MeshSource::MaterialMesh> m_SourceMateriel;
		std::vector<MeshSource::SourceMesh> m_SourceMeshes;
		std::vector<MeshSource::SourceVertex> m_SourceVertexData;

	    std::vector<Mesh::PerDrawObject> m_ShadePerDrawObjectVec;
		std::vector<Mesh::PerDrawObject> m_DepthPerDrawObjectVec;
	    std::vector<VertexBufferSlotArray> m_VertexBufferAttributeVec;

		std::vector<Shared<IndexBuffer>> m_ShadeIABVec;
		std::vector<Shared<IndexBuffer>> m_DepthIABVec;

	    std::vector<Shared<MeshSingle>> m_SingleMeshVec;
		std::vector<Shared<Material>> m_MaterialsVec;

		EntityNodes m_Nodes;

		Shared<StorageBuffer> m_StorageBuffer;
		Shared<MeshStatic> m_MeshStatic;

	private:
		friend Mesh;
		friend MeshSingle;
	};


}


