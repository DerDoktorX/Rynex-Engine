#include <rypch.h>
#include "StaticeRenderProxys.h"

#include <Rynex/Renderer/RenderProxy/Proxy.h>

#include <Rynex/Renderer/Objects/BoundingVolume.h>
#include <Rynex/Renderer/Materials/Material.h>
#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Rynex/Renderer/RenderCommand.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>
#include <Rynex/Memory/ElementVectorFunc.h>

namespace Rynex {


    StaticeRenderProxys::StaticeRenderProxys()
        : m_ProxyDrawCallGenerateMain()
        , m_ProxyDrawCallGenerateCurrent()
        , m_RenderProxysListData()
        , m_BatchManager()
        , m_DrawCallsVec()
    { 
    }

    StaticeRenderProxys::~StaticeRenderProxys()
    {
        Clear();
    }

    void StaticeRenderProxys::Clear()
    {

        m_BatchManager.Clear();
        m_DrawCallsVec.clear();

        m_ProxyDrawCallGenerateMain.Clear();
        m_ProxyDrawCallGenerateCurrent.Clear();

        m_RenderProxysListData.Clear();
    }

    void StaticeRenderProxys::BatchesClear()
    {
        m_BatchManager.Clear();
        m_ProxyDrawCallGenerateMain.ClearBatchManger();
        m_ProxyDrawCallGenerateCurrent.ClearBatchManger();
    }

    void StaticeRenderProxys::Add(int entity, uint32_t subMesh, const Shared<MeshSingle>& mesh, const Shared<Material>& materiel, const glm::mat4& model)
    {
        m_RenderProxysListData.Add(entity, subMesh, mesh, materiel, model);
    }

    void StaticeRenderProxys::UpdateTransform(int entity, uint32_t subMesh, const glm::mat4& model)
    {
        m_RenderProxysListData.UpdateTrasform(entity, subMesh, model);
    }

    void StaticeRenderProxys::Remove(int entity)
    {
        m_RenderProxysListData.Remove(entity);
    }





    bool StaticeRenderProxys::HasEntity(int entity) 
    {     
        return m_RenderProxysListData.HasEntity(entity);
    }

    void StaticeRenderProxys::RenderProxysMainSubmitDrawList()
    {
        SubmitDrawList();
    }
    void StaticeRenderProxys::EventCallback()
    {
        m_RenderProxysListData.EventCallback();
    }


    void StaticeRenderProxys::RenderProxysMainGenerate()
    {

        if(s_TestDrawCall)
        {
  
            if (m_RenderProxysListData.HasChangedMain())
            {
                m_ProxyDrawCallGenerateMain.ClearDrawList();

                if (CreateDrawListMain())
                    m_RenderProxysListData.ResetChangedMain();

            }
        }
        else
        {
            m_ProxyDrawCallGenerateMain.ClearDrawList();
            CreateDrawListMain();
        }

    }

    void StaticeRenderProxys::RenderProxysCurrentGenerate()
    {
        if (s_TestDrawCall)
        {
            if (m_RenderProxysListData.HasChangedCurent())
            { 
                m_ProxyDrawCallGenerateCurrent.ClearDrawList();

                if (CreateDrawListCurrent())
                    m_RenderProxysListData.ResetChangedCurent();

            }
        }
        else
        {
            m_ProxyDrawCallGenerateCurrent.ClearDrawList();
            CreateDrawListCurrent();
        }
    }

    void StaticeRenderProxys::RenderProxysCurrentSubmitDrawList()
    {
        m_ProxyDrawCallGenerateCurrent.SubmitShaderDrawListCurrent();
    }


    
    bool StaticeRenderProxys::CreateDrawListMain()
    {



        m_ProxyDrawCallGenerateMain.SetRenderTargetLayout(BufferLayout({
           { SDT::Float4, "Color" },
           { SDT::Int, "Entity" }
        }));
#if 0
        uint32_t drawIndex = 0;

        while (proxyIndex < proxyCount)
        {        
            // Renderer::GetDrawContext().PushScope("DrawCall", drawIndex);

            RenderProxy& proxy = renderProxyVec.AtSortedProxy(proxyIndex);


            m_ProxyDrawCallGenerateMain.NextDrawCall(proxy);

            // Renderer::GetDrawContext().PushScope("Entity", proxyIndex);
#if 1
            m_ProxyDrawCallGenerateMain.AddProxyData();
            // Renderer::GetDrawContext().PopScope();

            proxyIndex++;
#endif
            while(CheckProxyFromIndex(proxyIndex, proxyCount, m_ProxyDrawCallGenerateMain))
            {
                // Renderer::GetDrawContext().PushScope("Entity", proxyIndex);
                m_ProxyDrawCallGenerateMain.AddProxyData();
                // Renderer::GetDrawContext().PopScope();

                proxyIndex++;
            }
            m_ProxyDrawCallGenerateMain.SetupShaderDrawList();
            // Renderer::GetDrawContext().PopScope();
            drawIndex++;

        }
#elif 0
        uint32_t drawIndex = 0;

        while (proxyIndex < proxyCount)
        {
            // Renderer::GetDrawContext().PushScope("DrawCall", drawIndex);

            RenderProxy& proxy = renderProxyVec.AtSortedProxy(proxyIndex);
            RenderProxyKey renderProxyKey = proxy.GetKey();

            ProxyGroupView groupView = renderProxyVec.GetGroupView(renderProxyKey);
#if 1
            m_ProxyDrawCallGenerateMain.NextDrawCall(proxy);

            // Renderer::GetDrawContext().PushScope("Entity", proxyIndex);
            m_ProxyDrawCallGenerateMain.AddProxyData();
            // Renderer::GetDrawContext().PopScope();

            proxyIndex++;

            while (CheckProxyFromIndex(proxyIndex, proxyCount, m_ProxyDrawCallGenerateMain))
            {
                // Renderer::GetDrawContext().PushScope("Entity", proxyIndex);
                m_ProxyDrawCallGenerateMain.AddProxyData();
                // Renderer::GetDrawContext().PopScope();

                proxyIndex++;
            }
            m_ProxyDrawCallGenerateMain.SetupShaderDrawList();
            // Renderer::GetDrawContext().PopScope();
            drawIndex++;
#else
            m_ProxyDrawCallGenerateMain.NextDrawCall(groupView.At(0));

            m_ProxyDrawCallGenerateMain.AddProxyData();
            uint32_t curentFirstIndex = proxyIndex;
            proxyIndex++;
            while (CheckProxyFromIndex(proxyIndex, proxyCount, m_ProxyDrawCallGenerateMain))
            {
                RY_CORE_ASSERT(renderProxyKey == renderProxyVec.AtSortedProxy(proxyIndex).GetKey());

                // Renderer::GetDrawContext().PushScope("Entity", proxyIndex);
                m_ProxyDrawCallGenerateMain.AddProxyData();
                // Renderer::GetDrawContext().PopScope();

                proxyIndex++;
            }
            uint32_t countIndex = proxyIndex - curentFirstIndex;
            RY_CORE_ASSERT(countIndex == groupView.Size());
            if(proxyIndex < proxyCount)
            {
                RY_CORE_ASSERT(renderProxyKey != renderProxyVec.AtSortedProxy(proxyIndex).GetKey());
            }


            drawIndex++;
            m_ProxyDrawCallGenerateMain.SetupShaderDrawList();
#endif
        }
#else
        
        return CreateDrawList(&m_ProxyDrawCallGenerateMain);
    }// cache


    bool StaticeRenderProxys::CreateDrawListCurrent()
    {
        m_ProxyDrawCallGenerateCurrent.SetRenderTargetLayout(BufferLayout({}));
        return CreateDrawList(&m_ProxyDrawCallGenerateCurrent);
    }

    bool StaticeRenderProxys::CreateDrawList(ProxyDrawCallGenerate* proxyDrawCallGenerate)
    {
        using namespace Batch;
        auto& renderProxyVec = m_RenderProxysListData.GetRenderProxyVec();

        uint32_t proxyIndex = 0u;
        uint32_t proxyCount = renderProxyVec.Size();

        if(s_TestDrawCall)
        {
            RY_CORE_TRACE("Test proxy render print msg funktion.");
        }
        renderProxyVec.ForeachGroupView(
            [this, proxyCount, &proxyIndex, proxyDrawCallGenerate](RenderProxyKey renderProxyKey, ProxyGroupView groupView)-> void
            {
#if 1
                proxyDrawCallGenerate->SetProxyData(groupView.At(0));
                proxyDrawCallGenerate->NextDrawCall(groupView.At(0));
                proxyDrawCallGenerate->AddProxyData();
                proxyIndex++;
                const uint32_t groupCount = groupView.Size();
                for (uint32_t i = 1u; i < groupCount; i++)
                {
                    RenderProxy& renderProxy = groupView.At(i);
                    proxyDrawCallGenerate->SetProxyData(renderProxy);
                    proxyDrawCallGenerate->AddProxyData();
                    proxyIndex++;
                }


                proxyDrawCallGenerate->SetupShaderDrawList();
#else
                m_ProxyDrawCallGenerateMain.SubmitDraw(groupView);
#endif
            }
        );

#endif

        return proxyIndex == proxyCount;
    }

    uint32_t StaticeRenderProxys::CreateToDrawList(const DrawRenderResource& drawResources, uint32_t proxyIndex)
    {
#ifdef RY_SORT_KEY
        RY_CORE_NOT_IMPL();
        return -1;
#else
        constexpr int lodLevel = 0;
   
        auto& renderProxyVec = m_RenderProxysListData.GetRenderProxyVec();

        using namespace Batch;
        uint32_t proxyCount = renderProxyVec.Size();

        const RenderProxy& firstProxy = renderProxyVec.AtSortedProxy(proxyIndex);

        const glm::mat4& firstModelMatrix = firstProxy.m_Model;
        glm::mat4 firstNormlaeMatrix = glm::inverse(glm::transpose(firstModelMatrix));

        const Shared<Material>& materiel = firstProxy.materiel;
        const Shared<MeshSingle>& meshSingle = firstProxy.mesh;

        Shared<Shader>	shader = materiel->GetShaderForDraw(drawResources.layoutOutPut, lodLevel);
        int	renderMode = materiel->GetRenderMode(drawResources.layoutOutPut, lodLevel);

        Shared<UniformBuffer> materielUniform = materiel->GetMaterielUniformBuffer();
        Shared<Texture> texture = materiel->GetAlbedoTextures();
        Batch3DKey batchHandle = Batch3DKey(materiel, meshSingle, drawResources.layoutOutPut, lodLevel);

        BatchVAO& storeSubmiteVAO = m_BatchManager.GetBatchVertexAttributeObject(batchHandle);
        storeSubmiteVAO.Check();
        storeSubmiteVAO.Reset();




        BatchedRenderObjectVAO* batchRendererObjectVAO = nullptr;
        batchRendererObjectVAO = storeSubmiteVAO.GetDataEndPtr();


        batchRendererObjectVAO->Reset();
        batchRendererObjectVAO->materielUB = materielUniform;

        Render3DMeshObject renderObject = {
            firstModelMatrix
            , firstNormlaeMatrix
            , glm::ivec4{firstProxy.m_Entity, -10.0f, -21.0f, -32.0f}
        };
        batchRendererObjectVAO->AddRenderObject(renderObject);


        proxyIndex++;


        if (!s_RenderProxyInstancing)
        {
            SetupVertexBufferRenderObject(*batchRendererObjectVAO, firstProxy.mesh, lodLevel);

            DrawCallResource drawCallResource{
                texture,
                shader,
                (*batchRendererObjectVAO),
                firstProxy.mesh->GetShadePerDrawObjectIndrect(),
                renderMode
            };


            GenerateDrawCall(drawResources, drawCallResource);

            
            storeSubmiteVAO.Increment();
            storeSubmiteVAO.Check(); 
            batchRendererObjectVAO = storeSubmiteVAO.GetDataEndPtr();
            batchRendererObjectVAO->Reset();
            batchRendererObjectVAO->materielUB = materielUniform;
            
        }



        while (proxyIndex < proxyCount)
        {
            if (!s_RenderProxyInstancing)
            {
                batchRendererObjectVAO->Reset();
                batchRendererObjectVAO->materielUB = materielUniform;
            }
            const RenderProxy& proxy = renderProxyVec.AtSortedProxy(proxyIndex);

            if (proxy.materiel != firstProxy.materiel || proxy.mesh != firstProxy.mesh)
                break;


            const glm::mat4& modelMatrix = proxy.m_Model;
            glm::mat4 normaleMatrix = glm::inverse(glm::transpose(modelMatrix));

            Render3DMeshObject renderObject = {
               modelMatrix
                , normaleMatrix
                , glm::ivec4{proxy.m_Entity, -10.0f, -21.0f, -32.0f}
            };
            batchRendererObjectVAO->AddRenderObject(renderObject);

            proxyIndex++;
            if (!s_RenderProxyInstancing)
            {
                SetupVertexBufferRenderObject(*batchRendererObjectVAO, firstProxy.mesh, lodLevel);


                DrawCallResource drawCallResource{
                    texture,
                    shader,
                    (*batchRendererObjectVAO),
                    firstProxy.mesh->GetShadePerDrawObjectIndrect(),
                    renderMode
                };

                GenerateDrawCall(drawResources, drawCallResource);

                storeSubmiteVAO.Increment();
                storeSubmiteVAO.Check();
                batchRendererObjectVAO = storeSubmiteVAO.GetDataEndPtr();



            }

        }
        if (s_RenderProxyInstancing)
        {

            DrawCallResource drawCallResource{
                   texture,
                   shader,
                   (*batchRendererObjectVAO),
                   firstProxy.mesh->GetShadePerDrawObjectIndrect(),
                   renderMode
            };

            SetupVertexBufferRenderObject((*batchRendererObjectVAO), firstProxy.mesh, lodLevel);
            GenerateDrawCall(drawResources, drawCallResource);
        }

        storeSubmiteVAO.Reset();


        return proxyIndex;


#endif
    }


  

    void StaticeRenderProxys::GenerateDrawCall(const DrawRenderResource& drawResources, const DrawCallResource& drawCallResource)
    {

        const BatchedRenderObjectVAO& batchVAO = drawCallResource.batchVAO;



        Mesh::PerDrawObject drawElement = drawCallResource.perDrawObject;
        drawElement.m_InstancesCount = batchVAO.currentIndex;

        constexpr uint32_t bindSlotCameraUB = 1;
        constexpr uint32_t bindSlotShadowUB = 2;
        constexpr uint32_t bindSlotMaterielUB = 3;

        constexpr uint32_t bindSlotMaterielTex = 0;
        constexpr uint32_t bindSlotDepthShadowTex = 1;

        RY_CORE_ASSERT(0 < drawElement.m_InstancesCount);

        const Shared<VertexArray>& vao = batchVAO.vertexArray;
        ShaderDrawResource drawListRef = CreateShaderDrawResource();


        ShaderDrawResource* drawList = &drawListRef;
        drawList->m_RenderMode = drawCallResource.renderMode;
        drawList->m_IndicesCount = drawElement.m_InstancesCount;
        drawList->m_DrawElement = drawElement;
        drawList->m_VAO = vao;
        drawList->m_ShaderProgram = drawCallResource.shader;

        drawList->GetBindUniform().at(bindSlotMaterielUB) = batchVAO.materielUB;
        drawList->GetBindUniform().at(bindSlotCameraUB) = drawResources.cameraBuffer;
        drawList->GetBindUniform().at(bindSlotShadowUB) = drawResources.shadowCameraBuffer;

        drawList->GetBindTexture().at(bindSlotMaterielTex) = drawCallResource.texture;
        drawList->GetBindTexture().at(bindSlotDepthShadowTex) = drawResources.textureShadow;

        m_DrawCallsVec.emplace_back(drawListRef);

    }


    void StaticeRenderProxys::SubmitDrawList()
    {
        m_ProxyDrawCallGenerateMain.SubmitShaderDrawListMain();

    }

    uint32_t StaticeRenderProxys::RenderProxysMainBatch(uint32_t proxyIndex, const RenderProxy& first, uint32_t proxyCount)
    {
        return 0;
    }
    


    void StaticeRenderProxys::SetupVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO, const Shared<MeshSingle>& meshSingle, int lodLevel)
    {
        Shared<VertexArray>& vertexArray = batchedRenderObjectVAO.vertexArray;
        Shared<VertexBuffer>& instanceObjectVAB = batchedRenderObjectVAO.instanceObjectBuffer;

        uint32_t instance = batchedRenderObjectVAO.currentIndex;
        uint32_t byteSize = instance * sizeof(Batch::Render3DMeshObject);

        if (vertexArray == nullptr)
            vertexArray = VertexArray::Create();


        if (instanceObjectVAB == nullptr)
        {
            CreateVertexBufferRenderObject(batchedRenderObjectVAO, meshSingle, lodLevel);
        }
        else if (instanceObjectVAB->GetByteSize() < byteSize)
        {
            ResizeVertexBufferRenderObject(batchedRenderObjectVAO);
        }
        else if(instanceObjectVAB->GetByteSize() >= byteSize)
        {
            UploadeVertexBufferRenderObject(batchedRenderObjectVAO);
        }
       


    }

    void StaticeRenderProxys::CreateVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO, const Shared<MeshSingle>& meshSingle, int lodLevel)
    {
        constexpr uint32_t instanceIndex = 1u;
        constexpr bool aktive = true;

        Shared<VertexArray>& vertexArrayObject = batchedRenderObjectVAO.vertexArray;
        Shared<VertexBuffer>& instanceObjectVAB = batchedRenderObjectVAO.instanceObjectBuffer;

        uint32_t instance = batchedRenderObjectVAO.currentIndex;
        uint32_t byteSize = instance * sizeof(Batch::Render3DMeshObject);
        Batch::Render3DMeshObject* batchDataPtr = batchedRenderObjectVAO.renderObjectVec.data();

        BufferLayout layout = BufferLayout({
            { SDT::Float4x4, "a_ModelMatrix" },
            { SDT::Float4x4, "a_NormaleMatrix" },
            { SDT::Int, "a_EntityID" },
            { SDT::Int3, "a_Empty" }
        }, instanceIndex);
        layout.SetAutoCompress(true);

        instanceObjectVAB = VertexBuffer::Create(batchDataPtr, byteSize, BufferFlag::None, layout);

        const Shared<VertexBuffer>& vertexAttributeBufferPosition = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributePosition);
        const Shared<VertexBuffer>& vertexAttributeBufferTextureCoord = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeTextureCoord);
        const Shared<VertexBuffer>& vertexAttributeBufferNormale = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeNormale);

        const Shared<IndexBuffer>& geometryIAB = meshSingle->GetShadeIndexBuffer( /* lodLevel */);

        vertexArrayObject->ClearVertexBuffers();


        vertexArrayObject->AddVertexBuffer(vertexAttributeBufferPosition);
        vertexArrayObject->AddVertexBuffer(vertexAttributeBufferTextureCoord);
        vertexArrayObject->AddVertexBuffer(vertexAttributeBufferNormale);
        vertexArrayObject->AddVertexBuffer(instanceObjectVAB);
        vertexArrayObject->SetIndexBuffer(geometryIAB);
    }

    void StaticeRenderProxys::ResizeVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO)
    {
        uint32_t instance = batchedRenderObjectVAO.currentIndex;
        uint32_t byteSize = instance * sizeof(Batch::Render3DMeshObject);
        Batch::Render3DMeshObject* batchDataPtr = batchedRenderObjectVAO.renderObjectVec.data();

        Shared<VertexBuffer>& instanceObjectVAB = batchedRenderObjectVAO.instanceObjectBuffer;
        instanceObjectVAB->ResizeBuffer(batchDataPtr, byteSize);
    }

    void StaticeRenderProxys::UploadeVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO)
    {
        if (!batchedRenderObjectVAO.needUpdate)
            return;

        uint32_t instance = batchedRenderObjectVAO.currentIndex;
        uint32_t byteSize = instance * sizeof(Batch::Render3DMeshObject);
        Batch::Render3DMeshObject* batchDataPtr = batchedRenderObjectVAO.renderObjectVec.data();

        Shared<VertexBuffer>& instanceObjectVAB = batchedRenderObjectVAO.instanceObjectBuffer;
        instanceObjectVAB->SetData(batchDataPtr, byteSize);
    }


   bool StaticeRenderProxys::CheckProxyFromIndex(uint32_t proxyIndex, uint32_t proxyCount, ProxyDrawCallGenerate& drawCallGenerate)
   {
        return m_RenderProxysListData.CheckProxyFromIndex(proxyIndex, proxyCount, drawCallGenerate);
   }



}
