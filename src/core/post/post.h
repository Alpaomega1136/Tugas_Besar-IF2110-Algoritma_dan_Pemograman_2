#ifndef POST_H
#define POST_H

#include <stdio.h>
#include <stdlib.h>
#include "adt/mesin/mesinkata.h"
#include "adt/boolean.h"
#include "core/database.h"
#include "core/pengguna/pengguna.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"
#include "utils/content-mod.h"
#include "core/comment/comment.h"

/* * Menangani perintah POST
 * Format: POST;
 * User akan diminta memasukkan nama subgroddit, judul, dan konten secara interaktif.
 */
void handlePost(Word* buffer, int word_count);

/* * Menangani perintah VIEW_POST
 * Format: VIEW_POST <POST_ID>;
 */
void handleViewPost(Word* buffer, int word_count);

/* * Menangani perintah DELETE_POST
 * Format: DELETE_POST <POST_ID>;
 */
void handleDeletePost(Word* buffer, int word_count);

#endif