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

#include <algorithm>
#include <iostream>
#include <fstream>
#include <ctime>

#include "html_generator.h"
#include "package_audit.h"
#include "system_info.h"
#include "utils.h"

const auto packages = getInstalledPackages();

void sysInfo() {
    std::cout << "<===[  SYS INFO  ]===>" << std::endl;
    System sys = getOS();
    std::cout << "OS: " << sys.os << std::endl;
    std::cout << "OS Name: " << sys.osName << std::endl;
    std::cout << "OS Version: " << sys.osVersion << std::endl;
    std::cout << "Kernel Version: " << sys.kernelVersion << std::endl;

    double uptime = getUptime();
    std::cout << "Proc Uptime : " << (uptime >= 0.0 ? std::to_string(uptime) : "\n") << " secondes\n";
}

void packagesInfo() {
    std::cout << std::endl << "<===[  PACKAGES  ]===>" << std::endl;
    std::cout << "Installed packages: " << packages.size() << std::endl;

    // sort
    std::map<std::string, int> sectionCount;
    for (const auto& pkg : packages)
        sectionCount[pkg.section]++;

    std::vector<std::pair<std::string, int>> sortedSections(sectionCount.begin(), sectionCount.end());
    std::sort(sortedSections.begin(), sortedSections.end());

    std::cout << "\nPackages by section:\n";
    for (const auto& s : sortedSections) {
        std::cout << "╚ " << s.first << " : " << s.second << std::endl;
    }
}

void reportHTML() {
    // report html
    std::cout << "\n<===[  HTML REPORT  ]===>" << std::endl;
    time_t timestamp = time(nullptr);
    std::string header = "Audixor Report " + std::string(ctime(&timestamp));

    // Content html
    std::string htmlContent;

    // Packages
    std::string packagesHTML = "<details id='packages'>\n";
    packagesHTML += "<summary>Paquets installés (" + std::to_string(packages.size()) + ")</summary>\n";
    packagesHTML += generateTable({"Nom", "Version", "Section", "Taille (KB)", "Architecture", "Dependances"}, vectorToTable(packages, [](const PackageInfo& pkg) { return std::vector<std::string>{pkg.name, pkg.version, pkg.section, pkg.installedSize, pkg.arch, pkg.depends}; }));
    packagesHTML += "</details>\n";
    htmlContent += packagesHTML;

    generateHTML("/usr/local/share/audixor/templates/index.html", {
        {"TITLE", "Audixor Report"},
        {"HEADER", header},
        {"LINKS", "<li><a href='#packages'>Paquets</a></li>"},
        {"CONTENT", htmlContent}
    });
}

int main() {
    sysInfo();
    packagesInfo();
    reportHTML();

    return 0;
}
