//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>
#include <stdlib.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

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

typedef struct {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
} smmObj_nodeGrade_t;

//object generation
void* smmObj_genNodeGradeObj(char* name, int type, int credit, int energy)
{
    smmObj_nodeGrade_t* ptr = malloc(sizeof(smmObj_nodeGrade_t));

    strcpy(&ptr->name[0], name);
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;

    return ptr;
}

//member retrieving
char* smmObj_getBoardName(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return &oPtr->name[0];
}
int smmObj_getBoardType(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return oPtr->type;
}
int smmObj_getBoardCredit(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return oPtr->credit;
}
int smmObj_getBoardEnergy(void *ptr)
{
    smmObj_nodeGrade_t* oPtr = ptr;
    return oPtr->energy;
}

// 음식카드
typedef struct {
    char name[MAX_CHARNAME];
    int  energy;
} smmObj_foodCard_t;

void* smmObj_genFoodCardObj(char* name, int energy)
{
    smmObj_foodCard_t* ptr = malloc(sizeof(smmObj_foodCard_t));

    strcpy(&ptr->name[0], name);
    ptr->energy = energy;

    return ptr;
}

char* smmObj_getFoodName(void *ptr)
{
    smmObj_foodCard_t* oPtr = ptr;
    return &oPtr->name[0];
}
int smmObj_getFoodEnergy(void *ptr)
{
    smmObj_foodCard_t* oPtr = ptr;
    return oPtr->energy;
}

// 축제카드
typedef struct {
    char text[MAX_CHARNAME];
} smmObj_festCard_t;

void* smmObj_genFestCardObj(char* text)
{
    smmObj_festCard_t* ptr = malloc(sizeof(smmObj_festCard_t));

    strcpy(&ptr->text[0], text);

    return ptr;
}

char* smmObj_getFestText(void *ptr)
{
    smmObj_festCard_t* oPtr = ptr;
    return &oPtr->text[0];
}

// 수강 이력 (플레이어가 들은 강의 1개 기록)
typedef struct {
    char       name[MAX_CHARNAME];
    int        credit;
    smmGrade_e grade;
} smmObj_gradeRecord_t;

void* smmObj_genGradeRecordObj(char* name, int credit, smmGrade_e grade)
{
    smmObj_gradeRecord_t* ptr = malloc(sizeof(smmObj_gradeRecord_t));

    strncpy(ptr->name, name, MAX_CHARNAME - 1);
    ptr->name[MAX_CHARNAME - 1] = '\0';
    ptr->credit = credit;
    ptr->grade  = grade;

    return ptr;
}

char* smmObj_getGradeRecName(void *ptr)
{
    smmObj_gradeRecord_t* oPtr = ptr;
    return &oPtr->name[0];
}
int smmObj_getGradeRecCredit(void *ptr)
{
    smmObj_gradeRecord_t* oPtr = ptr;
    return oPtr->credit;
}
smmGrade_e smmObj_getGradeRecGrade(void *ptr)
{
    smmObj_gradeRecord_t* oPtr = ptr;
    return oPtr->grade;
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