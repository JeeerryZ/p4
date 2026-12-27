/*  This file is part of P4
 *
 *  Copyright (C) 1996-2017  J.C. Artés, P. De Maesschalck, F. Dumortier
 *                           C. Herssens, J. Llibre, O. Saleta, J. Torregrosa
 *
 *  P4 is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Lesser General Public License as published
 *  by the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#pragma GCC diagnostic ignored "-Wunused-result"

#include "lyapunov_mpf.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <filesystem>
#include <memory>
#include <string>

// --------------------------------------------------------------------------
//                      CREATE_SUM
// --------------------------------------------------------------------------

void create_sum(int k)
{
    int i;
    char file_name[PATH_LEN];
    char s[DIM2];

    const std::string table{"sum" + std::to_string(k) + ".tab"};
    std::string s2{table};
    std::string stored; // where the finished table is moved to, if anywhere

    if (env_windows) {
        if (win_sumtablepath != nullptr)
            s2 = win_sumtablepath + table;
    } else if (const char *dir = getenv("P4_DIR")) {
        stored = std::string{dir} + "/sumtables/" + table;
    }

    using File = std::unique_ptr<FILE, int (*)(FILE *)>;
    File fp1{fopen(s2.c_str(), "w"), &fclose};
    if (fp1 == nullptr) {
        printf("Cannot create sumtables.  Please check installation.\n");
        perror(s2.c_str());
        exit(-6);
    }
    for (i = 1; i < k; i++) {
        // check if table (k-i) exist.  If not create the table

        check_sum(file_name, k - i);
        const File fp2{fopen(file_name, "r"), &fclose};
        if (fp2 == nullptr) {
            perror(file_name);
            exit(-2);
        }
        do {
            if (fscanf(fp2.get(), "%199s", s) != 1)
                break;
            if (!feof(fp2.get()))
                fprintf(fp1.get(), "%d,%s\n", i, s);
        } while (!feof(fp2.get()));
    }
    fprintf(fp1.get(), "%d\n", k);
    fp1.reset(); // flush and close before the table is copied

    if (!stored.empty()) {
        namespace fs = std::filesystem;
        std::error_code error;
        fs::copy_file(s2, stored, fs::copy_options::overwrite_existing, error);
        if (error) {
            printf("Cannot store %s: %s\n", stored.c_str(),
                   error.message().c_str());
            return;
        }
        fs::remove(s2, error);
        fs::permissions(stored,
                        fs::perms::owner_read | fs::perms::owner_write |
                            fs::perms::group_read | fs::perms::group_write |
                            fs::perms::others_read | fs::perms::others_write,
                        fs::perm_options::add, error);
    }
}
