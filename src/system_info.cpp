/*
 * Created by Gabzdev on 12/26/25.
 *
 * Copyright (c) Gabzdev
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <sys/utsname.h>
#include <fstream>
#include <map>

#include "../include/system_info.h"

double getUptime() {
    std::ifstream file("/proc/uptime");

    if (!file.is_open())
        return -1.0;

    double uptime = 0.0;
    file >> uptime;
    if (file.fail())
        return -1.0;

    file.close();
    return uptime;
}

std::map<std::string, std::string> getOSRelease() {
    // Ubuntu, Debian, Fedora, CentOS et Arch
    std::ifstream file("/etc/os-release");
    std::map<std::string, std::string> osRelease;

    if (!file.is_open())
        return osRelease;

    std::string line;
    while (std::getline(file, line)) {
        size_t pos = line.find('=');

        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            if (!value.empty() && value.front() == '"') value.erase(0, 1);
            if (!value.empty() && value.back() == '"') value.pop_back();

            osRelease[key] = value;
        }
    }

    file.close();
    return osRelease;
}

System getOS() {
    System sys;

    utsname buffer{};
    if (uname(&buffer) != 0)
        return sys;

    auto os = getOSRelease();

    sys.os = buffer.sysname;
    sys.osName = os.contains("NAME") ? os["NAME"] : "N/A";
    sys.osVersion = os.contains("VERSION") ? os["VERSION"] : "N/A";
    sys.osID = os.contains("ID") ? os["ID"] : "N/A";
    sys.osVersionID = os.contains("VERSION_ID") ? os["VERSION_ID"] : "N/A";
    sys.kernelVersion = buffer.release;

    return sys;
}