//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;


// ===================== [추가 1] 상수 / 자료형 / 전역 변수 =====================
// ※ 명세서 2쪽에서 확인 후 고칠 값 (지금은 임시값)
#define INITENERGY          100     // 시작 에너지
#define EXP_SUCCESS_DIE     4       // 실험 성공 기준 주사위 값
#define GRADE_NUM           9       // 성적 종류 수 (A+ ~ C-)

// 음식카드 1장
typedef struct {
    char name[MAX_CHARNAME];
    int  energy;
} foodCard_t;

// 수강 기록 1개 (플레이어별 성적 목록에 저장)
typedef struct {
    char        name[MAX_CHARNAME];
    int         credit;
    smmGrade_e  grade;
} gradeRecord_t;

// 플레이어 1명
typedef struct {
    char name[MAX_CHARNAME];
    int  credit;            // 지금까지 들은 학점 합
    int  energy;
    int  position;
    int  flag_experiment;   // 1이면 실험 중
    int  flag_graduate;     // 1이면 졸업
} player_t;

static player_t player[MAX_PLAYER];
static int      player_nr = 0;

// 함수 매개변수 이름이 player(번호)라서 배열 player가 가려지는 함수에서 쓰는 도우미
static player_t* getPlayer(int idx)
{
    return &player[idx];
}

// [추가 3] 교수님 방식: 보드 칸은 DB(LISTNO_NODE)에 객체로 저장 -> idx 번째 칸 정보를 꺼내는 도우미
static char* nodeName(int idx)   { return smmObj_getBoardName(smmdb_getData(LISTNO_NODE, idx)); }
static int   nodeType(int idx)   { return smmObj_getBoardType(smmdb_getData(LISTNO_NODE, idx)); }
static int   nodeCredit(int idx) { return smmObj_getBoardCredit(smmdb_getData(LISTNO_NODE, idx)); }
static int   nodeEnergy(int idx) { return smmObj_getBoardEnergy(smmdb_getData(LISTNO_NODE, idx)); }

// ==============================================================================


//function prototypes
#if 0
int isGraduated(void); //check if any player is graduated
void generatePlayers(int n, int initEnergy); //generate a new player
void printGrades(int player); //print grade history of the player
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void printPlayerStatus(void); //print all player status at the beginning of each turn
float calcAverageGrade(int player); //calculate average grade of the player
smmGrade_e takeLecture(int player, char *lectureName, int credit); //take the lecture (insert a grade of the player)
void* findGrade(int player, char *lectureName); //find the grade from the player's grade history
void printGrades(int player); //print all the grade history of the player
#endif


void generatePlayers(int n, int initEnergy)
{
    int i;
    
    for (i=0;i<n;i++)
    {
        printf("%i'th player name:", i);
        scanf("%s", &player[i].name[0]);
        player[i].credit = 0;
        player[i].energy = initEnergy;
        player[i].position = 0;
        //
        fflush(stdin);
        player[i].flag_experiment = 0;
        player[i].flag_graduate = 0;
    }
}


int rolldie(int player)
{
    char c;
    printf(" Press any key to roll a die (press g to see grade): ");
    c = getchar();
    fflush(stdin);
    
#if 0
    if (c == 'g')
        printGrades(player);
#endif
    
    return (rand()%MAX_DIE + 1);
}


// ===================== [추가 2] 플레이어 / 성적 관련 함수 =====================

// 성적 -> 평점 (A+ 4.3 ... C- 1.7)
static float gradePoint(smmGrade_e g)
{
    static const float point[GRADE_NUM] =
        { 4.3f, 4.0f, 3.7f, 3.3f, 3.0f, 2.7f, 2.3f, 2.0f, 1.7f };
    return point[g];
}

// 이미 들은 강의면 그 기록의 주소, 아니면 NULL
void* findGrade(int player, char *lectureName)
{
    int list_nr = LISTNO_OFFSET_GRADE + player;   // 플레이어마다 성적 목록이 따로 있음
    gradeRecord_t *rec;
    int i;

    for (i = 0; i < smmdb_len(list_nr); i++)
    {
        rec = (gradeRecord_t*)smmdb_getData(list_nr, i);
        if (rec != NULL && strcmp(rec->name, lectureName) == 0)
            return rec;
    }
    return NULL;
}

// 수강: 성적을 랜덤으로 정해 기록에 넣고, 학점을 더함
smmGrade_e takeLecture(int player, char *lectureName, int credit)
{
    gradeRecord_t *rec = (gradeRecord_t*)malloc(sizeof(gradeRecord_t));
    smmGrade_e grade = (smmGrade_e)(rand() % GRADE_NUM);

    if (rec == NULL)
    {
        printf("[ERROR] takeLecture() : memory allocation failed\n");
        return grade;
    }

    strncpy(rec->name, lectureName, MAX_CHARNAME - 1);
    rec->name[MAX_CHARNAME - 1] = '\0';
    rec->credit = credit;
    rec->grade  = grade;

    smmdb_addTail(LISTNO_OFFSET_GRADE + player, rec);
    getPlayer(player)->credit += credit;

    return grade;
}

// 평균 평점 (학점 가중 평균)
float calcAverageGrade(int player)
{
    int list_nr = LISTNO_OFFSET_GRADE + player;
    gradeRecord_t *rec;
    float sum = 0.0f;
    int   credits = 0;
    int   i;

    for (i = 0; i < smmdb_len(list_nr); i++)
    {
        rec = (gradeRecord_t*)smmdb_getData(list_nr, i);
        sum     += gradePoint(rec->grade) * rec->credit;
        credits += rec->credit;
    }
    if (credits == 0)
        return 0.0f;
    return sum / credits;
}

void printGrades(int player)
{
    int list_nr = LISTNO_OFFSET_GRADE + player;
    gradeRecord_t *rec;
    int i;

    printf("---- %s's grade history ----\n", getPlayer(player)->name);
    if (smmdb_len(list_nr) == 0)
        printf(" (no lecture taken yet)\n");
    for (i = 0; i < smmdb_len(list_nr); i++)
    {
        rec = (gradeRecord_t*)smmdb_getData(list_nr, i);
        printf(" %i. %s (credit:%i) : %s\n", i + 1, rec->name, rec->credit, smmObj_getGradeName(rec->grade));
    }
    printf(" total credit : %i, average grade : %.2f\n", getPlayer(player)->credit, calcAverageGrade(player));
}

void printPlayerStatus(void)
{
    int i;

    printf("\n=========================== PLAYER STATUS ===========================\n");
    for (i = 0; i < player_nr; i++)
    {
        printf(" %s - position:%i (%s), credit:%i, energy:%i%s\n",
               player[i].name,
               player[i].position,
               nodeName(player[i].position),
               player[i].credit,
               player[i].energy,
               player[i].flag_experiment ? " [experiment]" : "");
    }
    printf("=====================================================================\n");
}

int isGraduated(void)
{
    int i;
    for (i = 0; i < player_nr; i++)
    {
        if (player[i].flag_graduate == 1)
            return 1;
    }
    return 0;
}

// step칸 이동. 집(0번 칸)을 지날 때마다 에너지 보충, 학점이 충분하면 졸업
void goForward(int player, int step)
{
    player_t *p = getPlayer(player);
    int i;

    printf("  %s moves %i step(s) from %s\n", p->name, step, nodeName(p->position));

    for (i = 0; i < step; i++)
    {
        p->position = (p->position + 1) % board_nr;   // 마지막 칸 다음은 첫 칸

        if (p->position == 0)
        {
            p->energy += nodeEnergy(0);
            printf("  %s passed home. energy +%i (now %i)\n", p->name, nodeEnergy(0), p->energy);

            if (p->credit >= GRADUATE_CREDIT)
            {
                p->flag_graduate = 1;
                printf("  %s has enough credits (%i)!\n", p->name, p->credit);
                return;
            }
        }
    }
}

// 실험 중인 턴: 에너지 소모 + 주사위로 성공/실패
static void doExperiment(int player)
{
    player_t *p = getPlayer(player);
    int die;

    printf("  %s is doing an experiment in %s...\n", p->name, nodeName(p->position));
    p->energy -= nodeEnergy(p->position);
    die = rolldie(player);
    printf("  die : %i (success if %i or more)\n", die, EXP_SUCCESS_DIE);

    if (die >= EXP_SUCCESS_DIE)
    {
        p->flag_experiment = 0;
        printf("  Experiment success! %s can move from the next turn.\n", p->name);
    }
    else
        printf("  Experiment failed. try again next turn.\n");
}
// ==============================================================================


//action code when a player stays at a node
void actionNode(int player)
{
    player_t   *p = getPlayer(player);
    int         type; // 지금 플레이어가 있는 칸의 유형 (type 값)
    int         pos    = p->position;
    char       *name   = nodeName(pos);
    int         credit = nodeCredit(pos);
    int         energy = nodeEnergy(pos);
    foodCard_t *food;
    smmGrade_e  grade;
    char        c;
    int         k;

    type = nodeType(pos);
    printf("  -> %s arrived at %s (%s)\n", p->name, name, smmObj_getNodeName(type));


    switch(type)
    {
        case smmNode_lecture:
            if (findGrade(player, name) != NULL)
            {
                printf("  You already took this lecture.\n");
            }
            else if (p->energy < energy)
            {
                printf("  Not enough energy (need %i, have %i).\n", energy, p->energy);
            }
            else
            {
                printf("  Take this lecture? (credit:%i, energy:%i)  y: take / other: drop : ", credit, energy);
                scanf(" %c", &c);
                fflush(stdin);
                if (c == 'y' || c == 'Y')
                {
                    p->energy -= energy;
                    grade = takeLecture(player, name, credit);
                    printf("  %s took %s !  grade : %s\n", p->name, name, smmObj_getGradeName(grade));
                }
                else
                    printf("  %s dropped %s.\n", p->name, name);
            }
            break;

        case smmNode_restaurant:
            p->energy += energy;
            printf("  %s ate something. energy +%i (now %i)\n", p->name, energy, p->energy);
            break;

        case smmNode_laboratory:
            printf("  Nothing to do here (not in an experiment).\n");
            break;

        case smmNode_home:
            printf("  Home sweet home.\n");
            break;

        case smmNode_gotoLab:
            for (k = 0; k < board_nr; k++)
            {
                if (nodeType(k) == smmNode_laboratory)
                    break;
            }
            if (k < board_nr)
            {
                p->position = k;
                p->flag_experiment = 1;
                printf("  %s goes to the laboratory (%s) for an experiment.\n", p->name, nodeName(k));
            }
            break;

        case smmNode_foodChance:
            if (food_nr > 0)
            {
                food = (foodCard_t*)smmdb_getData(LISTNO_FOODCARD, rand() % food_nr);
                p->energy += food->energy;
                printf("  Food card : %s !  energy %+i (now %i)\n", food->name, food->energy, p->energy);
            }
            break;

        case smmNode_festival:
            if (festival_nr > 0)
            {
                printf("  Festival mission : %s\n", (char*)smmdb_getData(LISTNO_FESTCARD, rand() % festival_nr));
            }
            break;

        default:
            break;
    }
}



int main(int argc, const char * argv[]) {
    
    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int pos = 0;
    int turn = 0;
    int i;
    
    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;
    
    srand(time(NULL));
    
    
    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig 
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }
    
    printf("Reading board component......\n");
    while (fscanf(fp, "%199s %d %d %d", name, &type, &credit, &energy) == 4) //read a node parameter set
    {
        //store the parameter set
        void* boardObj = smmObj_genNodeGradeObj(name, type, credit, energy, 0);
        smmdb_addTail(LISTNO_NODE, boardObj);
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);
    
    
    
    //2. food card config 
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }
    
    printf("\n\nReading food card component......\n");
    while (fscanf(fp, "%199s %d", name, &energy) == 2) //read a food parameter set
    {
        //store the parameter set
        foodCard_t *food = (foodCard_t*)malloc(sizeof(foodCard_t));
        if (food == NULL)
            break;
        strcpy(food->name, name);
        food->energy = energy;
        smmdb_addTail(LISTNO_FOODCARD, food);
        printf(" => %i. %s, charge:%i\n", food_nr, name, energy);
        food_nr++;
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", food_nr);
    
    
    
    //3. festival card config 
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }
    
    printf("\n\nReading festival card component......\n");
    while (fscanf(fp, "%199s", name) == 1) //read a festival card string
    {
        //store the parameter set
        char *fest = (char*)malloc(MAX_CHARNAME);
        if (fest == NULL)
            break;
        strcpy(fest, name);
        smmdb_addTail(LISTNO_FESTCARD, fest);
        printf(" => %i. %s\n", festival_nr, name);
        festival_nr++;
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);
    
    
    
    printf("\n\n\n\n\n");
    printf("=======================================================================\n");
    printf("-----------------------------------------------------------------------\n");
    printf("              Sookmyung Marble !! Let's Graduate (total credit : %i)!!\n", GRADUATE_CREDIT);
    printf("-----------------------------------------------------------------------\n");
    printf("=======================================================================\n");
    printf("\n\n\n\n\n");
    
    
    //2. Player configuration ---------------------------------------------------------------------------------
    do
    {
        //input player number to player_nr
        printf("Input No. of players (1 ~ %i) :", MAX_PLAYER);
        scanf("%d", &player_nr);
        fflush(stdin);
    }
    while (player_nr < 1 || player_nr > MAX_PLAYER);
    generatePlayers(player_nr, INITENERGY);
    
    //3. SM Marble game starts ---------------------------------------------------------------------------------
    while (isGraduated() == 0) //is anybody graduated?
    {
        int die_result;
        
        //4-1. initial printing
        printPlayerStatus();
        pos = player[turn].position;
        printf(" [%s's turn] (at %s)\n", player[turn].name, nodeName(pos));
        
        //4-2. die rolling (if not in experiment)
        if (player[turn].flag_experiment == 1)
        {
            doExperiment(turn);     // 실험 중이면 이동하지 않고 실험을 진행
        }
        else
        {
            die_result = rolldie(turn);
            
            //4-3. go forward
            goForward(turn, die_result);

            //4-4. take action at the destination node of the board
            if (player[turn].flag_graduate == 0)
                actionNode(turn);
        }
        
        //4-5. next turn
        if (player[turn].flag_graduate == 0)
            turn = (turn + 1) % player_nr;
    }
    
    printf("\n******** GAME OVER : %s graduated! ********\n", player[turn].name);
    for (i = 0; i < player_nr; i++)
        printGrades(i);
    
    return 0;
}