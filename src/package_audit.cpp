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

#include <fstream>
#include <sstream>

#include "../include/package_audit.h"

std::vector<PackageInfo> getInstalledPackages() {
    std::ifstream file("/var/lib/dpkg/status");
    std::vector<PackageInfo> packages;
    if (!file.is_open()) return packages;

    std::string line;
    PackageInfo currentPackage;
    bool inPackage = false;

    while (std::getline(file, line)) {
        if (line.empty()) {
            if (inPackage) {
                packages.push_back(currentPackage);
                currentPackage = PackageInfo();
                inPackage = false;
            }
            continue;
        }

        if (line.rfind("Package: ", 0) == 0) {
            currentPackage.name = line.substr(9);
            inPackage = true;
        } else if (line.rfind("Version: ", 0) == 0) {
            currentPackage.version = line.substr(9);
        } else if (line.rfind("Section: ", 0) == 0) {
            currentPackage.section = line.substr(9);
        } else if (line.rfind("Installed-Size: ", 0) == 0) {
            currentPackage.installedSize = line.substr(15); // KB
        } else if (line.rfind("Architecture: ", 0) == 0) {
            currentPackage.arch = line.substr(14);
        } else if (line.rfind("Depends: ", 0) == 0) {
            currentPackage.depends = line.substr(9);
        } else if (line.rfind("Priority: ", 0) == 0) {
            currentPackage.priority = line.substr(10);
        }
    }

    if (inPackage) {
        packages.push_back(currentPackage);
    }

    file.close();
    return packages;
}
