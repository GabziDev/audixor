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
#include <iostream>

#include "../include/html_generator.h"

void generateHTML(const std::string &templateFile, const std::map<std::string,std::string> &vars) {
    std::ifstream file(templateFile);
    if (!file.is_open()) {
        std::cerr << "Impossible d'ouvrir la template !" << std::endl;
        return;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string html = buffer.str();

    for (const auto& [key, value] : vars) {
        std::string placeholder = "{{" + key + "}}";
        size_t pos = 0;
        while ((pos = html.find(placeholder, pos)) != std::string::npos) {
            html.replace(pos, placeholder.length(), value);
            pos += value.length();
        }
    }

    std::string pathReport = "/var/log/audixor/output.html";
    system("mkdir -p /var/log/audixor");
    std::ofstream htmlReportFile(pathReport);

    if (htmlReportFile.is_open()) {
        htmlReportFile << html;
        htmlReportFile.close();

        std::cout << "Rapport gen avec succès : " << pathReport << std::endl;
    } else {
        std::cout << "Impossible de gen le rapport !" << std::endl;
    }
}

std::string generateTable(const std::vector<std::string> &header, const std::vector<std::vector<std::string>> &rows) {
    std::string content;

    if (header.empty())
        return "";

    content += "<table border='1' cellspacing='0'>\n";

    // Header
    content += "<tr>";
    for (const auto &th : header) {
        content += "<th>" + th + "</th>\n";
    }
    content += "</tr>";

    // Data
    for (const auto& tds : rows) {
        content += "<tr>";
        for (const auto& td : tds)
            content += "<td>" + td + "</td>";

        content += "</tr>\n";
    }

    content += "</table>";

    return content;
}