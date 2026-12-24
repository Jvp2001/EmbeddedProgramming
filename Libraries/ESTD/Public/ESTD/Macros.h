//
// Created by mirror on 21/12/2026.
//

#pragma once
#define ESTD_CAT_(A, B) A##B
#define ESTD_CAT(A, B) ESTD_CAT_(A, B)
#define ESTD_UNIQUE(Name) ESTD_CAT(Name, __COUNTER__)
