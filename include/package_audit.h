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
#ifndef AUDIXOR_PACKAGE_AUDIT_H
#define AUDIXOR_PACKAGE_AUDIT_H

#include <string>
#include <vector>

/// Information sur un paquet installé
struct PackageInfo {
    std::string name = "N/A";           // Nom du paquet
    std::string version = "N/A";        // Version installé du paquet
    std::string section = "N/A";        // Section du paquet (libs, utils, text, admin, net, ...)
    std::string installedSize = "N/A";  // Taille installé du paquet
    std::string arch = "N/A";           // Architecture du paquet
    std::string depends = "N/A";        // Dépendances du paquet
    std::string priority = "N/A";       // Priorité du paquet (required, important, standard, optional et extra)
};

/**
 * Recup la liste complète des paquets installé (Uniquement compatible sur les distrib basées sur Debian)
 *
 * @return std::vector<PackageInfo> Liste de tout les paquets installés
 */
std::vector<PackageInfo> getInstalledPackages();

#endif