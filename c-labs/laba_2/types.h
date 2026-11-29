#ifndef TYPES_H
#define TYPES_H

#define MAJOR_COUNT 10
#define NAME_LEN 100
#define MAX_BONUS 10
#define QUOTA_PERCENT 10
#define MAX_PEOPLE 1000
#define MAX_DIRS 5          
#define MAX_APPLICANTS 99   

typedef enum
{
    BENEFIT_NONE,
    BENEFIT_SPECIAL,
    BENEFIT_SEPARATE,
    BENEFIT_TARGET,
    BENEFIT_BVI
} Benefit;

typedef enum
{
    VIA_NO = -1,   
    VIA_GENERAL,   
    VIA_SPEC,      
    VIA_SEP,       
    VIA_TARGET,    
    VIA_BVI        
} EnrollVia;

typedef struct
{
    char name[NAME_LEN];
    int rus, math, phys, inf;
    int bonus;                  
    Benefit benefit;
    int consent;                
    int nDirs;                  
    int dirs[MAX_DIRS];         
    int enrolled;               
    EnrollVia via;              
} Applicant;

typedef struct
{
    char title[NAME_LEN];
    int places;
    Applicant *list[MAX_APPLICANTS];  
    int count;
} Major;

typedef struct
{
    int passScore;
    double avgNoBenefit, avgWithBenefit;
    int minScore, maxScore;
    int cntSpecial, cntSeparate, cntTarget, cntBVI;
    int placesSpec, placesSep, placesTarget, placesGeneral;
    int admSpec, admSep, admTarget, admBVI, admGeneral;
    double avgRus, avgMath, avgPhys, avgInf;
} Stats;

#endif
