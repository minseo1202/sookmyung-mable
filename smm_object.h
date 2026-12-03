//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

typedef enum smmNode {
    smmNode_lecture = 0,
    smmNode_restaurant,
    smmNode_laboratory,
    smmNode_home,
    smmNode_gotoLab,
    smmNode_foodChance,
    smmNode_festival
} smmNode_e;

typedef enum smmGrade {
    smmGrade_Ap = 0,
    smmGrade_A0,
    smmGrade_Am,
    smmGrade_Bp,
    smmGrade_B0,
    smmGrade_Bm,
    smmGrade_Cp,
    smmGrade_C0,
    smmGrade_Cm
} smmGrade_e;

//object generation
void* smmObj_genNodeGradeObj(char* name, int type, int credit, int energy);
void* smmObj_genFoodCardObj(char* name, int energy);
void* smmObj_genFestCardObj(char* text);
void* smmObj_genGradeRecordObj(char* name, int credit, smmGrade_e grade);

//member retrieving : board node
char* smmObj_getBoardName(void *ptr);
int smmObj_getBoardType(void *ptr);
int smmObj_getBoardCredit(void *ptr);
int smmObj_getBoardEnergy(void *ptr);

//member retrieving : food card
char* smmObj_getFoodName(void *ptr);
int smmObj_getFoodEnergy(void *ptr);

//member retrieving : festival card
char* smmObj_getFestText(void *ptr);

//member retrieving : 수강 이력 (grade record)
char* smmObj_getGradeRecName(void *ptr);
int smmObj_getGradeRecCredit(void *ptr);
smmGrade_e smmObj_getGradeRecGrade(void *ptr);

//element to string
char* smmObj_getNodeName(int type);
char* smmObj_getGradeName(smmGrade_e grade);

#endif /* smm_object_h */