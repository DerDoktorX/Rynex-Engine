#include <rypch.h>
#include <Rynex/Asset/EditorAssetManager.h>
#include <Rynex/Core/Log.h>

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

namespace Rynex {


	Log Log::s_LogInstance;


	Log::Log()
	{

	}

	Log::~Log()
	{
	}

	void Log::Init(const bool assetLogEnable)
	{
	    m_FolderName = Log::CreateLoggTimePointString();

	    m_NummberFormating = 0u;
		{
			std::vector<spdlog::sink_ptr> logSinks;
			logSinks.emplace_back(CreateShared<spdlog::sinks::stdout_color_sink_mt>());
	        const std::string filename = GetFilename("Rynex");
			logSinks.emplace_back(CreateShared<spdlog::sinks::basic_file_sink_mt>(filename, true));


			logSinks[0]->set_pattern("%^[%T] %n: %v%$");
			logSinks[1]->set_pattern("[%T] [%l] %n: %v");

			m_CoreLogger = std::make_shared<spdlog::logger>("RYNEX", begin(logSinks), end(logSinks));
			spdlog::register_logger(m_CoreLogger);
			m_CoreLogger->set_level(spdlog::level::trace);
			m_CoreLogger->flush_on(spdlog::level::trace);

			m_ClientLogger = std::make_shared<spdlog::logger>("APP", begin(logSinks), end(logSinks));
			spdlog::register_logger(m_ClientLogger);
			m_ClientLogger->set_level(spdlog::level::trace);
			m_ClientLogger->flush_on(spdlog::level::trace);
		}


		{
			{
				std::vector<spdlog::sink_ptr> logSinksGrafics;
			    const std::string filename = GetFilename("RynexGraficCreate" );
				logSinksGrafics.emplace_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename, true));
				logSinksGrafics[0]->set_pattern("[%T] [%l] %n: %v");

				m_CoreGraficsCreateLogger = std::make_shared<spdlog::logger>("CREATE", begin(logSinksGrafics), end(logSinksGrafics));

				spdlog::register_logger(m_CoreGraficsCreateLogger);
				m_CoreGraficsCreateLogger->set_level(spdlog::level::trace);
				m_CoreGraficsCreateLogger->flush_on(spdlog::level::trace);

			}

			{
				std::vector<spdlog::sink_ptr> logSinksGrafics;
			    const std::string filename = GetFilename("RynexGraficDelete");
				logSinksGrafics.emplace_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename, true));
				logSinksGrafics[0]->set_pattern("[%T] [%l] %n: %v");

				m_CoreGraficsDeleteLogger = std::make_shared<spdlog::logger>("DELETE", begin(logSinksGrafics), end(logSinksGrafics));

				spdlog::register_logger(m_CoreGraficsDeleteLogger);
				m_CoreGraficsDeleteLogger->set_level(spdlog::level::trace);
				m_CoreGraficsDeleteLogger->flush_on(spdlog::level::trace);
			}
		}

	    CreateAssetLogger(assetLogEnable);

		{
			std::vector<spdlog::sink_ptr> logSinksThread;

			logSinksThread.emplace_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
	        const std::string filename  = GetFilename("RynexThread");;
			logSinksThread.emplace_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename, true));
			logSinksThread[0]->set_pattern("%^[%T] %n: %v%$");
			logSinksThread[1]->set_pattern("[%T] [%l] %n: %v");

			m_ThreadLogger = std::make_shared<spdlog::logger>("[RYNEX][THREAD]", begin(logSinksThread), end(logSinksThread));

			spdlog::register_logger(m_ThreadLogger);
			m_ThreadLogger->set_level(spdlog::level::trace);
			m_ThreadLogger->flush_on(spdlog::level::trace);
		}
	}

    void Log::CreateAssetLogger(const bool value)
    {
	    std::vector<spdlog::sink_ptr> logSinksAsset;
	    if (value)
		    logSinksAsset.emplace_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
	    const std::string filename = GetFilename("RynexAsset");
		logSinksAsset.emplace_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename, true));
	    constexpr const char* filePatter = "[%T] [%l] %n: %v";
	    constexpr const char* consolePatter = "%^[%T] %n: %v%$";
	    if (value) // enable Asset console log mode.
	    {
	        logSinksAsset[0]->set_pattern(consolePatter);
	        logSinksAsset[1]->set_pattern(filePatter);
	    }
	    else
	    {
	        logSinksAsset[0]->set_pattern(filePatter);
	    }
        Shared<spdlog::logger> assetLogger = CreateShared<spdlog::logger>("[RYNEX][ASSET]", begin(logSinksAsset), end(logSinksAsset));




	    spdlog::register_or_replace(assetLogger);

	    assetLogger->set_level(spdlog::level::trace);
		assetLogger->flush_on(spdlog::level::trace);

	    m_CoreAssetLogger = assetLogger;
    }

    std::string Log::CreateLoggTimePointString()
    {
	    std::string initTimePoint = AssetRegistry::GetCurrentTimeStr();

	    initTimePoint.at(10) = '_';
	    initTimePoint.at(13) = '-';
	    initTimePoint.at(16) = '-';
	    const std::string logFolderName = "Log_"+initTimePoint;
	    return FileSystem::Path::SetupLogFolder(logFolderName);;
    }

    std::string Log::GetFilename(const std::string_view filename) const
    {
	    const std::string completeFilename(m_FolderName+"/"+filename.data()+".log");
	    return completeFilename;
    }

    void Log::Shutdown()
	{
		RY_CORE_WARN("Shutdown Log System!!!");
	    spdlog::shutdown();
		RY_DESTROY_REF(m_ThreadLogger);

		RY_DESTROY_REF(m_ClientLogger);
		RY_DESTROY_REF(m_CoreAssetLogger);

		RY_DESTROY_REF(m_CoreGraficsCreateLogger);
		RY_DESTROY_REF(m_CoreGraficsDeleteLogger);

		RY_DESTROY_REF(m_CoreAssetLogger);
		RY_DESTROY_REF(m_CoreMemoryLogger);
	}

	Log& Log::Get()
	{
		return s_LogInstance;
	}


	void Log::EnableLockNumberLoging()
	{
	}

	void Log::DisableLockNumberLoging()
	{
	}
}