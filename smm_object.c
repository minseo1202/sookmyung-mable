//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

#define MAX_NODE        50

#define SMMNODE_TYPE_LECTURE        0
#define SMMNODE_TYPE_RESTAURANT     1
#define SMMNODE_TYPE_LABORATORY     2
#define SMMNODE_TYPE_HOME           3
#define SMMNODE_TYPE_GOTOLAB        4
#define SMMNODE_TYPE_FOODCHANCE     5
#define SMMNODE_TYPE_FESTIVAL       6

#define SMMNODE_GRADE_APLUS         0
#define SMMNODE_GRADE_AZERO         1
#define SMMNODE_GRADE_AMINU         2
#define SMMNODE_GRADE_BPLUS         3
#define SMMNODE_GRADE_BZERO         4
#define SMMNODE_GRADE_BMINU         5
#define SMMNODE_GRADE_CPLUS         6
#define SMMNODE_GRADE_CZERO         7
#define SMMNODE_GRADE_CMINU         8

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotoLab",
    "foodChance",
    "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {
    "A+",
    "A0",
    "A-",
    "B+",
    "B0",
    "B-",
    "C+",
    "C0",
    "C-"
};

#if 0
static char board_name[MAX_NODE][MAX_CHARNAME];
static int board_type[MAX_NODE];
static int board_credit[MAX_NODE];
static int board_energy[MAX_NODE];
#endif
typedef struct {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
} smmObj_node_t;

smmObj_node_t smmObj_boardNode[MAX_NODE];
static int board_nr=0;

//object generation
void smmObj_genNode(char* name, int type, int credit, int energy)
{
    strcpy(&smmObj_boardNode[board_nr].name[0], name);
    smmObj_boardNode[board_nr].type = type;
    smmObj_boardNode[board_nr].credit = credit;
    smmObj_boardNode[board_nr].energy = energy;

    board_nr++;
}


//member retrieving
char* smmObj_getBoardName(int idx)
{
    return &smmObj_boardNode[idx].name[0];
}
int smmObj_getBoardType(int idx)
{
    return smmObj_boardNode[idx].type;
}
int smmObj_getBoardCredit(int idx)
{
    return smmObj_boardNode[idx].credit;
}
int smmObj_getBoardEnergy(int idx)
{
    return smmObj_boardNode[idx].energy;
}


//element to string
char* smmObj_getNodeName(int type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}