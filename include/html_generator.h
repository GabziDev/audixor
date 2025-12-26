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
#ifndef AUDIXOR_HTML_GENERATOR_H
#define AUDIXOR_HTML_GENERATOR_H

#include <map>
#include <string>
#include <vector>

/**
 * Genere le contenu HTML puis créer le fichier
 *
 * @param templateFile Chemin vers le fichier template html qui contient au moins ({{HEADER}}, {{LINKS}} et {{CONTENT}})
 * @param vars Variable {{...}} à remplacer dans le fichier HTML
 */
void generateHTML(const std::string &templateFile, const std::map<std::string,std::string> &vars);

/**
 * Genere un tableau HTML a partir avec un header et lignes
 *
 * @param header const std::vector<std::string> header
 * @param rows const std::vector<std::vector<std::string>> rows
 * @return Une chaine de caractere qui contient le tableau html
 */
std::string generateTable(const std::vector<std::string> &header, const std::vector<std::vector<std::string>> &rows);

#endif