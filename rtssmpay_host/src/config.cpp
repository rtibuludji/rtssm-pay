

#include <format>

#include <toml++/toml.hpp>
#include "config.hpp"

namespace rtssmpay::host
{

    namespace config
    {

        [[noreturn]]
        void fail(const std::filesystem::path &file, const std::string &msg)
        {
            throw std::runtime_error(std::format("{}: {}", file.string(), msg));
        }

        [[nodiscard]]
        std::filesystem::path resolve_path(const std::optional<std::filesystem::path> &config_file)
        {
            const char *name = "rtssmpay_host.toml";

            if (config_file)
            {
                if (!std::filesystem::is_regular_file(*config_file))
                {
                    throw std::runtime_error(std::format("config file not found: {}", config_file->string()));
                }

                return std::filesystem::absolute(*config_file);
            }

            /* if no from cli - check if define in env */
            if (const char *home = std::getenv("RTSSMPAY_HOME"); home && *home)
            {
                std::filesystem::path path = std::filesystem::path(home) / name; // join path argument
                if (!std::filesystem::is_regular_file(path))
                {
                    throw std::runtime_error(std::format("RTSSMPAY_HOME set but file not found: {}", path.string()));
                }

                return std::filesystem::absolute(path);
            }

            /* looking at /etc/rtssmpay/ */
            for (const std::filesystem::path &path : {std::filesystem::path("/etc/rtssmpay") / name, std::filesystem::path(name)})
            {
                if (std::filesystem::is_regular_file(path))
                {
                    return std::filesystem::absolute(path);
                }
            }

            throw std::runtime_error("no rtssmpay_host.toml found (--config, $RTSSMPAY_HOME, /etc/rtssmpay, ./)");
        }

        void check_keys(const std::filesystem::path &file, const toml::table &t, const char *section, std::initializer_list<std::string_view> allowed)
        {

            for (auto &&[k, v] : t)
            {
                bool ok = false;

                for (auto a : allowed)
                {
                    ok = ok || (k.str() == a);
                }

                if (!ok)
                {
                    fail(file, std::format("unknown key '{}.{}'", section, std::string(k.str())));
                }
            }
        }

        template <typename T>
        void read(const std::filesystem::path &file, const toml::table &t, std::string_view key, T &out, const char *section)
        {

            auto node = t[key];
            if (!node)
            {
                return;
            }

            auto v = node.template value<T>();
            if (!v)
            {
                fail(file, std::string("wrong type for '") + section + "." + std::string(key) + "'");
            }

            out = *v;
        }

        Host LoadConfig(const std::string_view file_path)
        {

            std::optional<std::filesystem::path> config_file;
            if (!file_path.empty())
            {
                config_file = file_path;
            }

            Host config;
            toml::table root;

            config.source = resolve_path(config_file);

            try
            {
                root = toml::parse_file(config.source.string());
            }
            catch (const toml::parse_error &e)
            {
                fail(config.source, std::format("{} (line: {}, col: {})", e.description(), e.source().begin.line, e.source().begin.column));
            }

            check_keys(config.source, root, "<root>", {"log"});

            if (const toml::table *log = root["log"].as_table())
            {
                auto &L = config.log;

                check_keys(config.source, *log, "log",
                           {"level", "pattern", "time_format", "timezone", "console", "file"});

                read(config.source, *log, "level", L.level, "log");
                read(config.source, *log, "pattern", L.pattern, "log");
                read(config.source, *log, "time_format", L.time_format, "log");
                read(config.source, *log, "timezone", L.timezone, "log");

                if (const toml::table *c = (*log)["console"].as_table()) {
                    check_keys(config.source, *c, "log.console", {"enabled", "level"});                    
                    read(config.source, *c, "enabled", L.console_enabled, "log.console");

                    if (auto v = (*c)["level"].value<std::string>()) {
                        L.console_level = *v;
                    }
                } 

                if (const toml::table* f = (*log)["file"].as_table()) {
                    check_keys(config.source, *f, "log.file", 
                        {"enabled", "directory", "filename", "max_size_mb", "max_backups"});
                
                    std::string dir = L.file_directory.string();
                    read(config.source, *f, "enabled", L.file_enabled, "log.file");
                    read(config.source, *f, "directory", dir, "log.file");
                    read(config.source, *f, "filename", L.file_name, "log.file");
                    read(config.source, *f, "max_size_mb", L.file_max_size_mb, "log.file");
                    read(config.source, *f, "max_backups", L.file_max_backups, "log.file");
                    L.file_directory = dir;
                }

                if (!L.console_enabled && !L.file_enabled)
                {
                    fail(config.source, "log: at least one of console/file must be enabled");
                }

                if (L.timezone != "utc" && L.timezone != "local")
                {
                   fail(config.source, "logging.timezone must be 'utc' or 'local'");
                }

                if (L.file_enabled && L.file_max_size_mb == 0)
                {
                    fail(config.source, "logging.file.max_size_mb must be > 0");
                }

                if (L.file_directory.is_relative()) {
                    L.file_directory = config.source.parent_path() / L.file_directory;                
                }
            }

            return config;
        }

    }

}