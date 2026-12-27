#pragma once
#include <Rynex/Renderer/API/Buffer.h>


namespace Rynex {

	struct AABB {
		glm::vec3 m_Min;
		glm::vec3 m_Max;

		AABB()
			: m_Min(glm::vec3(std::numeric_limits<float>::max()))
			, m_Max(glm::vec3(std::numeric_limits<float>::min()))
		{
		}

		AABB(const AABB&) = default;
		

		AABB(const glm::vec3& max, const glm::vec3& min)
			: m_Min(min)
			, m_Max(max)
		{ }

        explicit AABB(const std::vector<glm::vec3>& vertices)
			: m_Min(glm::vec3(std::numeric_limits<float>::max()))
			, m_Max(glm::vec3(std::numeric_limits<float>::min()))
		{
			for (const auto& vertex : vertices) {
				m_Min = glm::min(m_Min, vertex);
				m_Max = glm::max(m_Max, vertex);
			}
		}

		

		void operator=(const AABB& right)
		{
			m_Max = right.m_Max;
			m_Min = right.m_Min;
		}
	};

	
	struct Sphere {
		glm::vec3 m_Center;
		float m_Radius;

		Sphere() = default;
		Sphere(const Sphere&) = default;

		Sphere(const glm::vec3& center, float radius)
			: m_Center(center)
			, m_Radius(radius)
		{ }

		Sphere(const glm::vec3& max, const glm::vec3& min)
			: m_Center(glm::vec3{ 0.0f, 0.0f, 0.0f })
			, m_Radius(0.0f)
		{
			glm::vec3 center(max - min);
			center *= 0.5f;
			glm::vec3 reltive = center - max;
			m_Center = center;
			m_Radius = glm::length(reltive);
		}

		Sphere(const std::vector<glm::vec3>& vertices)
			: m_Center(glm::vec3{ 0.0f, 0.0f, 0.0f })
			, m_Radius(0.0f)
		{
			for (const auto& vertex : vertices) {
				m_Center += vertex;
			}
			m_Center /= static_cast<float>(vertices.size());
			for (const auto& vertex : vertices) {
				float distance = glm::distance(m_Center, vertex);
				m_Radius = glm::max(m_Radius, distance);
			}
		}

		
		void operator=(const Sphere& rigth)
		{
			m_Center = rigth.m_Center;
			m_Radius = rigth.m_Radius;

		}
	};

	struct Plane
	{
		glm::vec3 m_Normale;
		float m_Constant;

		Plane()
			: m_Normale(1.0f, 0.0f, 0.0f)
			, m_Constant(0.0f)
		{
		}
		Plane(const Plane&) = default;

		Plane(const glm::vec3& normale, float constant)
			: m_Normale(normale)
			, m_Constant(constant)
		{
		}

		Plane(float x, float y, float z, float constant)
			: m_Normale(x, y, z)
			, m_Constant(constant)
		{
		}

	    static Plane CreateViewFrustum(const glm::vec4& value)
		{
		    const float aPow2 = std::powf(value.x, 2.0f);
		    const float bPow2 = std::powf(value.y, 2.0f);
		    const float cPow2 = std::powf(value.z, 2.0f);
		    float sum = 0.0f;

		    sum += aPow2;
		    sum += bPow2;
		    sum += cPow2;

		    const float length = std::sqrtf(sum);
		    const glm::vec3 plane = glm::vec3(value) / length;
            const float constant = value.w / length;
		    return Plane(plane, constant);
		}
		
		void Normalize()
		{
			const float normaleLength = glm::length(m_Normale);
			const float inverseNormalLength = 1.0f / normaleLength;

			m_Normale *= inverseNormalLength;
			m_Constant *= inverseNormalLength;
		}

		void operator=(const Plane& right)
		{
			m_Normale = right.m_Normale;
			m_Constant = right.m_Constant;
		}
	};

	class BoundingVolume
	{
	public:
		BoundingVolume();
		~BoundingVolume();
		BoundingVolume(const BoundingVolume& b);
		BoundingVolume(const glm::vec3& max, const glm::vec3& min);
		BoundingVolume(const glm::vec3& max, const glm::vec3& min, const glm::vec3& center, float radius);
		BoundingVolume(const AABB& aabb, const Sphere& sphere);

		BoundingVolume(const Shared<VertexBuffer>& vertexBuffer, BufferElement& postionElement);
		BoundingVolume(std::array<glm::vec3, 8>& points); 
		void SetBoxAABB(const Shared<VertexBuffer>& vertexBuffer, BufferElement& postionElement);
		void SetBoxAABB(const Shared<VertexBuffer>& vertexBuffer, const Shared<IndexBuffer>& indexBuffer, BufferElement& postionElement);

		void SetBoxAABB(std::array<glm::vec3, 8>& points);

		const glm::vec3& GetMin() const { return m_AABB.m_Min; }
		const glm::vec3& GetMax() const { return m_AABB.m_Max; }

		glm::vec3 GetMin(const glm::mat4& model) const;
		glm::vec3 GetMax(const glm::mat4& model) const;


		const AABB& GetAABB() const { return m_AABB; }
		AABB GetAABB(const glm::mat4& model) const;
		const Sphere& GetSphere() const { return m_Sphere; }
		Sphere GetSphere(const glm::mat4& model) const;
		const glm::vec3& GetCenter() const { return m_Sphere.m_Center; }
		glm::vec3 GetCenter(const glm::mat4& model) const;

		float GetRadius() const { return m_Sphere.m_Radius; }
		bool GetRadius(const glm::mat4& model, const glm::mat4& inverseViewProjtion) const;

		void operator=(const BoundingVolume& rigth);
	
	private:
		
		void CalculatMinMax(const std::vector<unsigned char>& data, uint32_t offset, BufferElement element);
		void FindeRadius(const std::vector<unsigned char>& data, uint32_t offset, BufferElement element);

		void CheckValues(glm::vec<2, float>* value);
		void CheckValues(glm::vec<3, float>* value);
		void CheckValues(glm::vec<4, float>* value);

		void CheckValues(glm::vec<2, int>* value);
		void CheckValues(glm::vec<3, int>* value);
		void CheckValues(glm::vec<4, int>* value);

		void CheckValues(glm::vec<2, uint32_t>* value);
		void CheckValues(glm::vec<3, uint32_t>* value);
		void CheckValues(glm::vec<4, uint32_t>* value);

		void CheckRadius(glm::vec<2, float>* value);
		void CheckRadius(glm::vec<3, float>* value);
		void CheckRadius(glm::vec<4, float>* value);

		void CheckRadius(glm::vec<2, int>* value);
		void CheckRadius(glm::vec<3, int>* value);
		void CheckRadius(glm::vec<4, int>* value);

		void CheckRadius(glm::vec<2, uint32_t>* value);
		void CheckRadius(glm::vec<3, uint32_t>* value);
		void CheckRadius(glm::vec<4, uint32_t>* value);

	private:

		AABB	m_AABB;
		Sphere	m_Sphere;
	};
	

	
}

