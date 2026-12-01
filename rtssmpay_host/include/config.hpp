#ifndef __RTSSMPAY_HOST_CONFIG_HPP__
#define __RTSSMPAY_HOST_CONFIG_HPP__

#include <string>
#include <string_view>
#include <optional>
#include <cstdint>
#include <filesystem>




namespace rtssmpay::host {

namespace config {

struct Log {
  std::string level{"info"};
  std::string pattern{"%(time) [%(thread_id)] %(log_level:<8) %(logger:<14) %(message)"};
  std::string time_format{"%Y-%m-%dT%H:%M:%S.%Qns"};
  std::string timezone{"utc"};

  bool                        console_enabled{true};
  std::optional<std::string>  console_level;

  bool                        file_enabled{false};
  std::filesystem::path       file_directory{"logs"};
  std::string                 file_name{"rtssmpay_host.log"};
  std::uint64_t               file_max_size_mb{100};
  std::uint32_t               file_max_backups{10};
};

struct Host {
  std::filesystem::path source;
  Log                   log;
};

Host LoadConfig(const std::string_view file_path);

}


}

#endif