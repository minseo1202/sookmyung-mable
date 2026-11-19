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
void smmObj_genNode(char* name, int type, int credit, int energy);

//member retrieving
char* smmObj_getBoardName(int idx);
int smmObj_getBoardType(int idx);
int smmObj_getBoardCredit(int idx);
int smmObj_getBoardEnergy(int idx);

//element to string
char* smmObj_getNodeName(int type);
char* smmObj_getGradeName(smmGrade_e grade);

#endif /* smm_object_h */