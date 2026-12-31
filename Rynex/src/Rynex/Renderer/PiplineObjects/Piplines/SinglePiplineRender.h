#pragma once
#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>

namespace Rynex {

	class SingleMeshPiplineRenderShade : public PiplineRenderBase
	{
	private:
		enum 
		{
			State_MaxEntityRender = 1,
			State_MaxNotUpdateDraws = 100,

			TextureBinding_Albedo = 0,
			TextureBinding_Shadow = 1,


			UniformBinding_RenderObject = 0,
			UniformBinding_MainCamera = 1,
			UniformBinding_LightCamera = 2,
			UniformBinding_Materiel = 3
		};
		struct RenderObject
		{
			glm::mat4 m_ModelMatrix;
			glm::mat4 m_NormalMatrix;
			int m_EntityID;
			int m_Empty[3] = { -10, -11, -12 };
		};

		struct RenderObjectState
		{
			RenderObject m_Object;
			int m_EntityID;
			bool m_Update;

			RenderObjectState()
				: m_Object({ glm::mat4(0.0f), glm::mat4(0.0f), -1, { -10, -11, -12 } })
				, m_EntityID(-1)
				, m_Update(true)
			{
			}

			RenderObjectState(const glm::mat4& modelMatrix, const int entityID)
			{
				m_EntityID = entityID;
				
				const glm::mat4 modelInverse = glm::inverse(modelMatrix);
				const glm::mat4 modelTranspose = glm::transpose(modelInverse);
				m_Object.m_EntityID = m_EntityID;
				m_Object.m_ModelMatrix = modelMatrix;
				m_Object.m_NormalMatrix = modelTranspose;
				m_Update = true;
			}

			RenderObjectState(const RenderObjectState&) = default;

			void SetObject(const glm::mat4& modelMatrix, const int entityID)
			{
				if (entityID != m_EntityID || modelMatrix != m_Object.m_ModelMatrix)
				{
					const glm::mat4 modelInverse = glm::inverse(modelMatrix);
					const glm::mat4 modelTranspose = glm::transpose(modelInverse);

					m_EntityID = entityID;
					m_Object.m_ModelMatrix = modelMatrix;
					m_Object.m_EntityID = m_EntityID;
				
					m_Object.m_NormalMatrix = modelTranspose;
					m_Update = true;
				}
			}
			void Updated()
			{
				m_Update = false;
			}

			bool NeedUpdate() const
			{
				return m_Update;
			}
			

			bool operator==(const RenderObjectState& renderObject) const
			{
				const bool resultEntt = this->m_EntityID == renderObject.m_EntityID;
				const bool resultModel = this->m_Object.m_ModelMatrix == renderObject.m_Object.m_ModelMatrix;
				return resultEntt && resultModel;
			}

			
		};
	public:
		SingleMeshPiplineRenderShade();
		SingleMeshPiplineRenderShade(const SingleMeshPiplineRenderShade&) = default;

		virtual ~SingleMeshPiplineRenderShade();

		virtual void SubmitRenderTargetResource(ViewPassStorage& viewPass) override;
		virtual void SubmitRenderTargetResourceReadImg(const Shared<Texture>& texture) override;
		virtual void SubmitRenderTargetResourceReadUB(const Shared<UniformBuffer>& buffer)override;

		virtual BufferLayout GetExpectedOutput() const override
		{
			RY_REMBER_FUNC_CHANGE("Implemnt function check if the out put layout matches the out put layout from shader!");
			return BufferLayout();
		}
		virtual void SetExpectedOutput(const BufferLayout& output) override
		{
			RY_REMBER_FUNC_CHANGE("Implemnt function check if the out put layout matches the out put layout from shader!");
		}

		

		virtual void SetCameraUniformBuffer(Shared<UniformBuffer> cameraBuffer) override;
		virtual void SetDisplayUniformBuffer(Shared<UniformBuffer> displayBuffer) override;

		virtual void SubmitRenderObject(const glm::mat4& model, uint32_t& storeIndex, int entityID) override;
		virtual PiplineResultState SubmitEntityMeshObject(const SingleMeshObject& singleMesh, const Shared<Shader>& shader
			, const glm::mat4& model, uint32_t& storeIndex, int entityID) override;


		virtual void SetDataMangingFlags(PiplineManagingState flags) override;
		virtual PiplineManagingState GetDataMangingFlags() const override;

		virtual void SetRenderFlags(int flags) override;
		virtual int GetRenderFlags() const override;
		
		virtual void DrawNow(RenderPassCollectionScope& renderPassCollectionScope) override;
		virtual void DrawNow(RenderPassCollectionScope& renderPassCollectionScope, int flags) override;

		virtual uint32_t GetCurrentEntityRender() const override;
		virtual uint32_t GetMaxEntityRender() const override;

		virtual uint32_t GetFrameCountNotUpdate() const override;
		virtual uint32_t GetMaxFrameCountNotUpdate() const override { return State_MaxNotUpdateDraws; }

		virtual bool Empty() const override;
		virtual bool IsFull()const override;

		virtual void Clear() override;
		virtual void ClearRenderObjects() override;

		virtual uint64_t GetShaderNumber() const override { return reinterpret_cast<uint64_t>(m_Shader.get()); }
		virtual uint64_t GetVertexBufferNumber() const override;
		virtual uint64_t GetIndexBufferNumber() const override;
		virtual uint64_t GetIndirectBufferNumber() const override;
		virtual uint64_t GetTextureNumber() const override;
		virtual uint64_t GetUniformBufferNumber() const override;

		virtual uint64_t GetStorageBufferNumber() const override;

		virtual Shared<PiplineRenderBase> Copy() const override { return CreateShared<SingleMeshPiplineRenderShade>(*this); }

	private:
		int CheckSubmitMeshObject(const Shared<Shader>& shader, const SingleMeshObject& singleMesh);
		void SubmitResources(const Shared<Shader>& shader, const SingleMeshObject& singleMesh);

		template<typename T>
		static void CheckObject(Shared<T>& a, const Shared<T>& b, int& result, int notVaildState, int noSpaceLeft = 0)
		{
			if (a != b && nullptr != a)
				result = result | noSpaceLeft;

			if(nullptr == b)
				result = result | notVaildState;
		}

		
		void BeforeDrawCall();
		void BindResources();
		void UnbindResources();
	private:
		Shared<Shader> m_Shader;
		Shared<UniformBuffer> m_CameraBuffer;
		Shared<UniformBuffer> m_LightBuffer;
		Shared<UniformBuffer> m_ModelBuffer;
		Shared<UniformBuffer> m_MaterielBuffer;

		Shared<Texture> m_AlbedoTex;
		Shared<Texture> m_ShadowTex;
		Shared<VertexArray> m_VertexArray;

		RenderObjectState m_RenderObject;
		SingleMeshObject m_SingleMeshObject;
		uint32_t m_InstanceCount;
		uint32_t m_DrawsAfterLastUpdate;
		PiplineManagingState m_ManagingMode;
		int m_RenderMode;
	};

	class SingleMeshPiplineRenderDepth : public PiplineRenderBase
	{
	private:
		enum
		{
			State_MaxEntityRender = 1,
			State_MaxNotUpdateDraws = 100,

			TextureBinding_Albedo = 0,
			TextureBinding_Shadow = 1,


			UniformBinding_RenderObject = 0,
			UniformBinding_LightCamera = 1,
		};
		struct RenderObject
		{
			glm::mat4 ModelMatrix;
		};

		struct RenderObjectState
		{
			RenderObject Object;
			int EntityID;
			bool Update;

			RenderObjectState()
				: Object({ glm::mat4(0.0f) })
				, EntityID(-1)
				, Update(true)
			{
			}

			RenderObjectState(const glm::mat4& modelMatrix, const int entityID)
			{
				EntityID = entityID;

				glm::mat4 modelInverse = glm::inverse(modelMatrix);
				glm::mat4 modelTranspose = glm::transpose(modelInverse);
				Object.ModelMatrix = modelMatrix;
				Update = true;
			}

			RenderObjectState(const RenderObjectState&) = default;

			void SetObject(const glm::mat4& modelMatrix, const int entityID)
			{
				if (entityID != EntityID || modelMatrix != Object.ModelMatrix)
				{
					const glm::mat4 modelInverse = glm::inverse(modelMatrix);
					const glm::mat4 modelTranspose = glm::transpose(modelInverse);

					EntityID = entityID;
					Object.ModelMatrix = modelMatrix;

					Update = true;
				}
			}
			void Updated()
			{
				Update = false;
			}

			bool NeedUpdate() const
			{
				return Update;
			}


			bool operator==(const RenderObjectState& renderObject) const
			{
				const bool resultEntt = this->EntityID == renderObject.EntityID;
				const bool resultModel = this->Object.ModelMatrix == renderObject.Object.ModelMatrix;
				return resultEntt && resultModel;
			}


		};
	public:
		SingleMeshPiplineRenderDepth();
		SingleMeshPiplineRenderDepth(const SingleMeshPiplineRenderDepth&) = default;

		virtual ~SingleMeshPiplineRenderDepth();

		virtual void SubmitRenderTargetResource(ViewPassStorage& viewPass) override {};
		virtual void SubmitRenderTargetResourceReadUB(const Shared<UniformBuffer>& buffer)override {};
		virtual void SubmitRenderTargetResourceReadImg(const Shared<Texture>& texture) override {};

		virtual BufferLayout GetExpectedOutput() const override
		{
			RY_REMBER_FUNC_CHANGE("Implemnt function check if the out put layout matches the out put layout from shader!");
			return BufferLayout();
		}

		virtual void SetExpectedOutput(const BufferLayout& output) override
		{
			RY_REMBER_FUNC_CHANGE("Implemnt function check if the out put layout matches the out put layout from shader!");
		}
		

		virtual void SetCameraUniformBuffer(Shared<UniformBuffer> cameraBuffer) override;
		virtual void SetDisplayUniformBuffer(Shared<UniformBuffer> displayBuffer) override;

		virtual PiplineResultState SubmitEntityMeshObject(const SingleMeshObject& singleMesh, const Shared<Shader>& shader
			, const glm::mat4& model, uint32_t& storeIndex, int entityID) override;
		virtual void SubmitRenderObject(const glm::mat4& model, uint32_t& storeIndex, int entityID) override;

		virtual void SetDataMangingFlags(PiplineManagingState flags) override;
		virtual PiplineManagingState GetDataMangingFlags() const override;

		virtual void SetRenderFlags(int flags) override;
		virtual int GetRenderFlags() const override;

		virtual void DrawNow(RenderPassCollectionScope& renderPassCollectionScope) override;
		virtual void DrawNow(RenderPassCollectionScope& renderPassCollectionScope, int flags) override;

		virtual uint32_t GetCurrentEntityRender() const override;
		virtual uint32_t GetMaxEntityRender() const override;

		virtual uint32_t GetFrameCountNotUpdate() const override;
		virtual uint32_t GetMaxFrameCountNotUpdate() const override { return State_MaxNotUpdateDraws; }

		virtual bool Empty() const override;
		virtual bool IsFull()const override;

		virtual void Clear() override;
		virtual void ClearRenderObjects() override;

		virtual uint64_t GetShaderNumber() const override { return reinterpret_cast<uint64_t>(m_Shader.get()); }
		virtual uint64_t GetVertexBufferNumber() const override;
		virtual uint64_t GetIndexBufferNumber() const override;
		virtual uint64_t GetIndirectBufferNumber() const override;
		virtual uint64_t GetTextureNumber() const override;
		virtual uint64_t GetUniformBufferNumber() const override;

		virtual uint64_t GetStorageBufferNumber() const override;

		virtual Shared<PiplineRenderBase> Copy() const override { return CreateShared<SingleMeshPiplineRenderDepth>(*this); }
	private:
		int CheckSubmitMeshObject(const Shared<Shader>& shader, const SingleMeshObject& singleMesh);
		void SubmitResources(const Shared<Shader>& shader, const SingleMeshObject& singleMesh);

		template<typename T>
		static void CheckObject(Shared<T>& a, const Shared<T>& b, int& result, int notVaildState, int noSpaceLeft = 0)
		{
			if (a != b && nullptr != a)
				result = result | noSpaceLeft;

			if (nullptr == b)
				result = result | notVaildState;
		}

		void BeforeDrawCall();
		void BindResources();
		void UnbindResources();
	private:
		Shared<Shader> m_Shader;
		Shared<UniformBuffer> m_LightBuffer;
		Shared<UniformBuffer> m_ModelBuffer;

		Shared<VertexArray> m_VertexArray;
		RenderObjectState m_RenderObject;
		SingleMeshObject m_SingleMeshObject;
		uint32_t m_InstanceCount;
		uint32_t m_DrawsAfterLastUpdate;
		PiplineManagingState m_ManagingMode;
		int m_RenderMode;
	};
}


