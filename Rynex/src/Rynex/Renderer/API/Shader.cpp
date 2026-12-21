#include <rypch.h>
#include "Shader.h"

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Platform/OpenGL/OpenGLShader.h>
#include <Rynex/Asset/Base/AssetManager.h>


namespace Rynex {
	
	Shared<Shader> Shader::Create(const std::string& source, const std::string& name)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Cuurently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return std::make_shared<OpenGLShader>(source, name);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<Shader> Shader::Create(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Cuurently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return std::make_shared<OpenGLShader>(name, vertexSrc, fragmentSrc);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<Shader> Shader::CreateAsync(std::string&& source)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Cuurently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return std::make_shared<OpenGLShader>(std::move(source));
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<Shader> Shader::Default()
	{

		if(Renderer::IsInit())
		{
		    FileSystem::Path path("Engine-Resources/Editor-Assets/shaders/Default_Rynex-Editor_Shader.glsl");
		    return AssetManager::GetAsset<Shader>(path);
		}
		return nullptr;
	}

	void Shader::Shutdown()
	{
	}

	
	


	void ShaderLibary::Add(const std::string& name,const Shared<Shader>& shader)
	{
		RY_CORE_ASSERT(!Exist(name), "Shader olrady exist");
		m_Shaders[name] = shader;
	}

	void ShaderLibary::Add(const Shared<Shader>& shader)
	{
		auto name = shader->GetName();;
		Add(name, shader);
	}


	Shared<Shader> ShaderLibary::Get(const std::string& name)
	{
		RY_CORE_ASSERT(Exist(name), "Shader not exist!");
		return m_Shaders[name];
	}

	bool ShaderLibary::Exist(const std::string& name)
	{
		return m_Shaders.find(name) != m_Shaders.end();
	}

	
	

	

	

}