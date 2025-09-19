#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define UNSPECIFIED -1  // Constant to represent unspecified attributes
//question for TA
//1. was part 1) c a mistake? (I printed 3.1 and 3.2) keep both, make it clear that I have two versions
// 2. What should the output look like for BOTH REPL queries? I have it as a sentence, that's fine
// that says ____(Time for [Name] in [Race] is [Time]. Should I print out the corresponding RPT and/or PNCZ tuples instead?
//Date for "E. Allen" in race "CSC Marathon" sponsored by "Psyke": 2023-11-11
//also for the 2nd repl, this exact result was printed twice, so I have logic to prevent printing duplicates, is that fine? NO PRINT IT TWICE!!
//also, if there are no matching results, can I just say "no tuples found" or should I also say "name not found", "sponsor doesn't exist", etc. with it? No tuples found without any extra parts is fine (unless you want extra parts)
//3. what should I do about part 3 4? The table would not have any results if we did it that way. Should I do one that way and another with Date= "2023-11-11" which has a sponsor? Sure do both, make it clear that I did both.

/*
//TUPLELIST is a pointer to a struct TUPLE
typedef struct TUPLE *TUPLELIST;
struct TUPLE {
    int StudentId;
    char Name[30];
    char Address[50];
    char Phone[8];
    TUPLELIST Next;
    //pointer can join tuples together into a bucket list
};
typedef TUPLELIST HASHTABLE[1009];
//should be a SNAP HASHTABLE but hashtable is an array of size 1009, common size in C
//its an array of pointers to the structs, it's the heads of the bucket lists
//h(t)
*/
//part 3 struct start

typedef struct RDRS_Multi *RDRS_Multi_TUPLELIST;
struct RDRS_Multi {
    char Sponsor[30];
    RDRS_Multi_TUPLELIST Next;

};
typedef RDRS_Multi_TUPLELIST RDRS_Multi_HASHTABLE[1009];


typedef struct RPT_Projection *RPT_Projection_TUPLELIST;

struct RPT_Projection {
    int PId;
    RPT_Projection_TUPLELIST Next;

};
typedef RPT_Projection_TUPLELIST RPT_Projection_HASHTABLE[1009];

typedef struct RDRS_Join *RDRS_Join_TUPLELIST;
struct RDRS_Join {
    char Race[30];
    char Date[11];
    char Sponsor[30];
    RDRS_Join_TUPLELIST Next;
};
typedef RDRS_Join_TUPLELIST RDRS_Join_HASHTABLE[1009];

unsigned int hashRDRS(const char* str) {
    unsigned int hash = 0;
    while (*str) {
        hash = (hash * 31) + (*str++);
    }
    return hash % 1009;  // Ensure the hash fits within the table size
}



//part 3 struct ends

//PNCZ TABLE STARTS
typedef struct PNCZ *PNCZ_TUPLELIST;
struct PNCZ {
    int PId;
    char Name[30];
    char City[30];
    int Zip;
    PNCZ_TUPLELIST Next;
    //pointer can join tuples together into a bucket list
};

typedef PNCZ_TUPLELIST PNCZHASHTABLE[1009];

//PNCZ Hash Function

int hashPNCZ(int PId) {
    return PId % 1009;
}

// PNCZ Delete Function

void deletePNCZ(PNCZHASHTABLE table, int PId, const char* Name, const char* City, int Zip) {
    // Determine whether to search a specific bucket or all buckets
    int start = (PId != UNSPECIFIED) ? hashPNCZ(PId) : 0;
    int end = (PId != UNSPECIFIED) ? start + 1 : 1009;

    for (int i = start; i < end; i++) {
        PNCZ_TUPLELIST temp = table[i];
        PNCZ_TUPLELIST prev = NULL;

        while (temp != NULL) {
            int match = 1;

            // Check for matching attributes (or ignore if unspecified)
            if (PId != UNSPECIFIED && temp->PId != PId) {
                match = 0;
            }
            if (Name != NULL && strcmp(temp->Name, Name) != 0) {
                match = 0;
            }
            if (City != NULL && strcmp(temp->City, City) != 0) {
                match = 0;
            }
            if (Zip != UNSPECIFIED && temp->Zip != Zip) {
                match = 0;
            }

            // If a matching tuple is found, delete it
            if (match) {
                if (prev == NULL) {
                    // If it's the first element in the chain
                    table[i] = temp->Next;
                } else {
                    // Bypass the current element
                    prev->Next = temp->Next;
                }
                PNCZ_TUPLELIST toDelete = temp;
                temp = temp->Next;
                free(toDelete);  // Free the memory
                printf("Deleted participant with PId: %d\n", PId);
                return;  // Return after deleting one match
            }

            prev = temp;
            temp = temp->Next;
        }
    }

    printf("Participant not found!\n");
}



// PNCZ Lookup Function

PNCZ_TUPLELIST lookupPNCZ( int PId, char* Name, char* City, int Zip, PNCZHASHTABLE table) {
    PNCZ_TUPLELIST resultHead = NULL;  // Head of the result linked list
    PNCZ_TUPLELIST resultTail = NULL;  // Tail pointer for efficient appending

    // Search within a single bucket if PId is specified
    if (PId != UNSPECIFIED) {
        unsigned int index = hashPNCZ(PId);
        PNCZ_TUPLELIST temp = table[index];

        while (temp != NULL) {
            int match = 1;

            // Check matching attributes
            if (PId != UNSPECIFIED && temp->PId != PId) {
                match = 0;
            }
            if (Name != NULL && (strcmp(temp->Name, Name) != 0)) {
                match = 0;
            }
            if (City != NULL && (strcmp(temp->City, City) != 0)) {
                match = 0;
            }
            if (Zip != UNSPECIFIED && temp->Zip != Zip) {
                match = 0;
            }

            if (match) {
                // Allocate memory for a new node
                PNCZ_TUPLELIST newNode = malloc(sizeof(*newNode));
                if (newNode == NULL) {
                    perror("Failed to allocate memory for result node");
                    return resultHead;
                }
                *newNode = *temp;  // Copy the tuple
                newNode->Next = NULL;

                // Append to the result list
                if (resultHead == NULL) {
                    resultHead = newNode;
                    resultTail = newNode;
                } else {
                    resultTail->Next = newNode;
                    resultTail = newNode;
                }
            }

            temp = temp->Next;  // Move to the next tuple in the list
        }
    } else {
        // Search all buckets if PId is unspecified
        //printf("searching all buckets");
        for (int i = 0; i < 1009; i++) {
            PNCZ_TUPLELIST temp = table[i];


            while (temp != NULL) {
                int match = 1;

                // Check matching attributes
                if (Name != NULL && (strcmp(temp->Name, Name) != 0)) {
                    match = 0;
                }
                if (City != NULL && (strcmp(temp->City, City) != 0)) {
                    match = 0;
                }
                if (Zip != UNSPECIFIED && temp->Zip != Zip) {
                    match = 0;
                }

                if (match) {
                    //printf("we got a match");
                    // Allocate memory for a new node
                    PNCZ_TUPLELIST newNode = malloc(sizeof(*newNode));
                    if (newNode == NULL) {
                        perror("Failed to allocate memory for result node");
                        return resultHead;
                    }
                    *newNode = *temp;  // Copy the tuple
                    //printf(newNode->Name);
                    newNode->Next = NULL;

                    // Append to the result list
                    if (resultHead == NULL) {
                        resultHead = newNode;
                        resultTail = newNode;
                    } else {
                        resultTail->Next = newNode;
                        resultTail = newNode;
                    }
                }

                temp = temp->Next;  // Move to the next tuple in the list
            }
        }
    }
    return resultHead;  // Return the head of the result linked list
}



// PNCZ Insert Function
void insertPNCZ(int PId, char* Name, char* City, int Zip, PNCZHASHTABLE table) {
    unsigned int index = hashPNCZ(PId);
    // Check if the tuple already exists in the hash table (no duplicates)
    if (lookupPNCZ(PId, Name, City, Zip, table) != NULL) {
        printf("Duplicate tuple found, not inserting: PId = %d, Name = %s, City = %s, Zip = %d\n", PId, Name, City, Zip);
        return;  // Duplicate found, do not insert
    }

    // Debug print to check if the function is being called correctly
    //printf("Inserting PId: %d at index: %d\n", PId, index);

    // Create a new tuple (PNCZ record)
    PNCZ_TUPLELIST newTuple = (PNCZ_TUPLELIST)malloc(sizeof(struct PNCZ));
    if (newTuple == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    newTuple->PId = PId;
    strncpy(newTuple->Name, Name, sizeof(newTuple->Name) - 1);
    strncpy(newTuple->City, City, sizeof(newTuple->City) - 1);
    newTuple->Zip = Zip;
    newTuple->Next = NULL;

    // Insert the tuple into the hash table at the hashed index
    if (table[index] == NULL) {
        table[index] = newTuple;
    } else {
        // Collision: Use chaining to handle it
        PNCZ_TUPLELIST temp = table[index];
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = newTuple;
    }

    //printf("Inserted: %s, %s, %d\n", Name, City, Zip);  // Debug print for confirmation
}



//PNCZ TABLE ENDS

//RPT TABLE STARTS


typedef struct RPT *RPT_TUPLELIST;
struct RPT {
    char Race[30];
    int PId;
    char Time[9];
    RPT_TUPLELIST Next;
};

typedef RPT_TUPLELIST RPTHASHTABLE[1009];

unsigned int hashRPTStringtoHash(char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = hash * 31 + *str++;
    }
    return hash;
}

int hashRPT(int PId, char *race) {
    unsigned int hashRace=hashRPTStringtoHash(race);

    return (PId + hashRace) % 1009;
}

void deleteRPT(char* Race, int PId, char* Time, RPTHASHTABLE table) {
    int start = (PId != UNSPECIFIED && Race != NULL) ? hashRPT(PId, Race) : 0;
    int end = (PId != UNSPECIFIED) ? start + 1 : 1009;

    for (int i = start; i < end; i++) {
        RPT_TUPLELIST temp = table[i];
        RPT_TUPLELIST prev = NULL;

        while (temp != NULL) {
            int match = 1;

            // Check for matching attributes (or ignore if unspecified)

            if (Race != NULL && strcmp(temp->Race, Race) != 0) {
                match = 0;
            }
            if (PId != UNSPECIFIED && temp->PId != PId) {
                match = 0;
            }
            if (Time != NULL && strcmp(temp->Time, Time) != 0) {
                match = 0;
            }

            // If a matching tuple is found, delete it
            if (match) {
                if (prev == NULL) {
                    // If it's the first element in the chain
                    table[i] = temp->Next;
                } else {
                    // Bypass the current element
                    prev->Next = temp->Next;
                }
                RPT_TUPLELIST toDelete = temp;
                temp = temp->Next;
                free(toDelete);  // Free the memory
                return;  // Return after deleting one match
            }

            prev = temp;
            temp = temp->Next;
        }
    }
    printf("Tuple not found!\n");
}


RPT_TUPLELIST lookupRPT(char *Race, int PId, char *Time, RPTHASHTABLE table) {
    RPT_TUPLELIST resultHead = NULL;  // Head of the result linked list
    RPT_TUPLELIST resultTail = NULL;
    //printf("testing lookupPNCZ\n");
    if (PId != UNSPECIFIED && Race != NULL) {
        unsigned int index = hashRPT(PId, Race);
        RPT_TUPLELIST temp = table[index];

        while (temp != NULL) {
            int match = 1;

            // Check for matching attributes
            if (PId != UNSPECIFIED && temp->PId != PId) {
                match = 0;  // No match for PId
            }
            if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                match = 0;  // No match for Name
            }
            if (Time != NULL && (strcmp(temp->Time, Time) != 0)) {
                match = 0;  // No match for City
            }

            if (match) {
                RPT_TUPLELIST newNode = malloc(sizeof(*newNode));
                if (newNode == NULL) {
                    perror("Failed to allocate memory for result node");
                    return resultHead;
                }
                *newNode = *temp;  // Copy the tuple
                newNode->Next = NULL;

                // Append to the result list
                if (resultHead == NULL) {
                    resultHead = newNode;
                    resultTail = newNode;
                } else {
                    resultTail->Next = newNode;
                    resultTail = newNode;
                }
            }

            temp = temp->Next;  // Move to the next tuple in the list
        }
    } else {
        // Search all buckets if PId is unspecified
        printf("searching all buckets");
        for (int i = 0; i < 1009; i++) {
            RPT_TUPLELIST temp = table[i];


            while (temp != NULL) {
                int match = 1;

                // Check matching attributes
                if (PId != UNSPECIFIED && temp->PId != PId) {
                    match = 0;  // No match for PId
                }
                if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                    match = 0;  // No match for Name
                }
                if (Time != NULL && (strcmp(temp->Time, Time) != 0)) {
                    match = 0;  // No match for City
                }


                if (match) {
                    printf("we got a match");
                    // Allocate memory for a new node
                    RPT_TUPLELIST newNode = malloc(sizeof(*newNode));
                    if (newNode == NULL) {
                        perror("Failed to allocate memory for result node");
                        return resultHead;
                    }
                    *newNode = *temp;  // Copy the tuple
                    newNode->Next = NULL;

                    // Append to the result list
                    if (resultHead == NULL) {
                        resultHead = newNode;
                        resultTail = newNode;
                    } else {
                        resultTail->Next = newNode;
                        resultTail = newNode;
                    }
                }

                temp = temp->Next;  // Move to the next tuple in the list
            }
        }
    }

    return resultHead;  // Return NULL if no matching tuple is found
}



void insertRPT(char* Race, int PId, char* Time, RPTHASHTABLE table) {
    unsigned int index = hashRPT(PId, Race);
    // checking if the tuple specified already exists in relation
    if (lookupRPT( Race, PId, Time, table) != NULL) {
        printf("Duplicate tuple found, not inserting: PId = %d, Race = %s, Time = %s\n", PId, Race, Time);
        return;
    }


    RPT_TUPLELIST newTuple = (RPT_TUPLELIST)malloc(sizeof(struct RPT));
    if (newTuple == NULL) {
        return;
    }
    strncpy(newTuple->Race, Race, sizeof(newTuple->Race) - 1);
    newTuple->PId = PId;
    strncpy(newTuple->Time, Time, sizeof(newTuple->Time) - 1);
    newTuple->Next = NULL;

    // Insert the tuple where it was hashed
    if (table[index] == NULL) {
        table[index] = newTuple;
    } else {
        //Link node onto previous node in linked list
        RPT_TUPLELIST temp = table[index];
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = newTuple;
    }
}

typedef struct RD *RD_TUPLELIST;
struct RD {
    char Race[30];
    char Date[11];
    RD_TUPLELIST Next;
};

typedef RD_TUPLELIST RDHASHTABLE[1009];

unsigned int hashRDStringtoHash(char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = hash * 31 + *str++;
    }
    return hash;
}

int hashRD(char *race, char *date) {
    unsigned int hashRace=hashRDStringtoHash(race);
    unsigned int hashDate=hashRDStringtoHash(date);

    return (hashRace + hashDate) % 1009;
}

void deleteRD(char* Race, char* Date, RDHASHTABLE table) {
    // Determine whether to search a specific bucket or all buckets
    int start = (Race != NULL && Date !=NULL) ? hashRD(Race, Date) : 0;
    int end = (Race != NULL && Date !=NULL) ? start + 1 : 1009;

    for (int i = start; i < end; i++) {
        RD_TUPLELIST temp = table[i];
        RD_TUPLELIST prev = NULL;

        while (temp != NULL) {
            int match = 1;

            // Check for matching attributes (or ignore if unspecified)
            if (Race != NULL && strcmp(temp->Race, Race) != 0) {
                match = 0;
            }
            if (Date != NULL && strcmp(temp->Date, Date) != 0) {
                match = 0;
            }

            // If a matching tuple is found, delete it
            if (match) {
                if (prev == NULL) {
                    // If it's the first element in the chain
                    table[i] = temp->Next;
                } else {
                    // Bypass the current element
                    prev->Next = temp->Next;
                }
                RD_TUPLELIST toDelete = temp;
                temp = temp->Next;
                free(toDelete);  // Free the memory
                return;  // Return after deleting one match
            }

            prev = temp;
            temp = temp->Next;
        }
    }

    printf("Participant not found!\n");
}

RD_TUPLELIST lookupRD(char* Race, char* Date, RDHASHTABLE table) {
    RD_TUPLELIST resultHead = NULL;  // Head of the result linked list
    RD_TUPLELIST resultTail = NULL;  // Tail pointer for efficient appending

    // Search within a single bucket if PId is specified
    if (Race != NULL && Date !=NULL) {
        unsigned int index = hashRD(Race, Date);
        RD_TUPLELIST temp = table[index];

        while (temp != NULL) {
            int match = 1;

            // Check matching attributes
            if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                match = 0;
            }
            if (Date != NULL && (strcmp(temp->Date, Date) != 0)) {
                match = 0;
            }

            if (match) {
                // Allocate memory for a new node
                RD_TUPLELIST newNode = malloc(sizeof(*newNode));
                if (newNode == NULL) {
                    perror("Failed to allocate memory for result node");
                    return resultHead;
                }
                *newNode = *temp;  // Copy the tuple
                newNode->Next = NULL;

                // Append to the result list
                if (resultHead == NULL) {
                    resultHead = newNode;
                    resultTail = newNode;
                } else {
                    resultTail->Next = newNode;
                    resultTail = newNode;
                }
            }

            temp = temp->Next;  // Move to the next tuple in the list
        }
    } else {
        for (int i = 0; i < 1009; i++) {
            RD_TUPLELIST temp = table[i];


            while (temp != NULL) {
                int match = 1;

                // Check matching attributes
                if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                    match = 0;
                }
                if (Date != NULL && (strcmp(temp->Date, Date) != 0)) {
                    match = 0;
                }

                if (match) {
                    // Allocate memory for a new node
                    RD_TUPLELIST newNode = malloc(sizeof(*newNode));
                    if (newNode == NULL) {
                        perror("Failed to allocate memory for result node");
                        return resultHead;
                    }
                    *newNode = *temp;  // Copy the tuple
                    newNode->Next = NULL;

                    // Append to the result list
                    if (resultHead == NULL) {
                        resultHead = newNode;
                        resultTail = newNode;
                    } else {
                        resultTail->Next = newNode;
                        resultTail = newNode;
                    }
                }

                temp = temp->Next;  // Move to the next tuple in the list
            }
        }
    }
    return resultHead;  // Return the head of the result linked list
}

void insertRD(char* Race, char* Date, RDHASHTABLE table) {
    unsigned int index = hashRD(Race, Date);
    // Check if the tuple already exists in the hash table (no duplicates)
    if (lookupRD(Race, Date, table) != NULL) {
        return;  // Duplicate found, do not insert
    }

    RD_TUPLELIST newTuple = (RD_TUPLELIST)malloc(sizeof(struct RD));
    if (newTuple == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    strncpy(newTuple->Race, Race, sizeof(newTuple->Race) - 1);
    strncpy(newTuple->Date, Date, sizeof(newTuple->Date) - 1);
    newTuple->Next = NULL;

    // Insert the tuple into the hash table at the hashed index
    if (table[index] == NULL) {
        table[index] = newTuple;
    } else {
        // Collision: Use chaining to handle it
        RD_TUPLELIST temp = table[index];
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = newTuple;
    }
}






typedef struct RS *RS_TUPLELIST;
struct RS {
    char Race[30];
    char Sponsor[30];
    RS_TUPLELIST Next;
};

typedef RS_TUPLELIST RSHASHTABLE[1009];


unsigned int hashRSStringtoHash(char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = hash * 31 + *str++;
    }
    return hash;
}

int hashRS(char *race, char *sponsor) {
    unsigned int hashRace=hashRSStringtoHash(race);
    unsigned int hashSponsor=hashRSStringtoHash(sponsor);

    return (hashRace + hashSponsor) % 1009;
}

void deleteRS(char* Race, char* Sponsor, RSHASHTABLE table) {
    // Determine whether to search a specific bucket or all buckets
    int start = (Race != NULL && Sponsor !=NULL) ? hashRS(Race, Sponsor) : 0;
    int end = (Race != NULL && Sponsor != NULL) ? start + 1 : 1009;

    for (int i = start; i < end; i++) {
        RS_TUPLELIST temp = table[i];
        RS_TUPLELIST prev = NULL;

        while (temp != NULL) {
            int match = 1;

            // Check for matching attributes (or ignore if unspecified)

            if (Race != NULL && strcmp(temp->Race, Race) != 0) {
                match = 0;
            }
            if (Sponsor != NULL && strcmp(temp->Sponsor, Sponsor) != 0) {
                match = 0;
            }


            // If a matching tuple is found, delete it
            if (match) {
                if (prev == NULL) {
                    // If it's the first element in the chain
                    table[i] = temp->Next;
                } else {
                    // Bypass the current element
                    prev->Next = temp->Next;
                }
                RS_TUPLELIST toDelete = temp;
                temp = temp->Next;
                free(toDelete);  // Free the memory
                return;  // Return after deleting one match
            }

            prev = temp;
            temp = temp->Next;
        }
    }


}

RS_TUPLELIST lookupRS(char* Race, char* Sponsor, RSHASHTABLE table) {
    RS_TUPLELIST resultHead = NULL;  // Head of the result linked list
    RS_TUPLELIST resultTail = NULL;  // Tail pointer for efficient appending

    // Search within a single bucket if PId is specified
    if (Race != NULL && Sponsor != NULL) {
        unsigned int index = hashRS(Race, Sponsor);
        RS_TUPLELIST temp = table[index];

        while (temp != NULL) {
            int match = 1;

            // Check matching attributes
            if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                match = 0;
            }
            if (Sponsor != NULL && (strcmp(temp->Sponsor, Sponsor) != 0)) {
                match = 0;
            }

            if (match) {
                // Allocate memory for a new node
                RS_TUPLELIST newNode = malloc(sizeof(*newNode));
                if (newNode == NULL) {
                    perror("Failed to allocate memory for result node");
                    return resultHead;
                }
                *newNode = *temp;  // Copy the tuple
                newNode->Next = NULL;

                // Append to the result list
                if (resultHead == NULL) {
                    resultHead = newNode;
                    resultTail = newNode;
                } else {
                    resultTail->Next = newNode;
                    resultTail = newNode;
                }
            }

            temp = temp->Next;  // Move to the next tuple in the list
        }
    } else {
        // Search all buckets if PId is unspecified
        for (int i = 0; i < 1009; i++) {
            RS_TUPLELIST temp = table[i];


            while (temp != NULL) {
                int match = 1;

                // Check matching attributes
                if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                    match = 0;
                }
                if (Sponsor != NULL && (strcmp(temp->Sponsor, Sponsor) != 0)) {
                    match = 0;
                }

                if (match) {

                    RS_TUPLELIST newNode = malloc(sizeof(*newNode));
                    if (newNode == NULL) {
                        perror("Failed to allocate memory for result node");
                        return resultHead;
                    }
                    *newNode = *temp;  // Copy the tuple
                    newNode->Next = NULL;

                    // Append to the result list
                    if (resultHead == NULL) {
                        resultHead = newNode;
                        resultTail = newNode;
                    } else {
                        resultTail->Next = newNode;
                        resultTail = newNode;
                    }
                }

                temp = temp->Next;  // Move to the next tuple in the list
            }
        }
    }
    return resultHead;  // Return the head of the result linked list
}

void insertRS(char* Race, char* Sponsor, RSHASHTABLE table) {
    unsigned int index = hashRS(Race, Sponsor);
    // Check if the tuple already exists in the hash table (no duplicates)
    if (lookupRS(Race, Sponsor, table) != NULL) {
        return;  // Duplicate found, do not insert
    }

    // Create a new tuple (PNCZ record)
    RS_TUPLELIST newTuple = (RS_TUPLELIST)malloc(sizeof(struct RS));
    if (newTuple == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    strncpy(newTuple->Race, Race, sizeof(newTuple->Race) - 1);
    strncpy(newTuple->Sponsor, Sponsor, sizeof(newTuple->Sponsor) - 1);
    newTuple->Next = NULL;

    // Insert the tuple into the hash table at the hashed index
    if (table[index] == NULL) {
        table[index] = newTuple;
    } else {
        // Collision: Use chaining to handle it
        RS_TUPLELIST temp = table[index];
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = newTuple;
    }

}




typedef struct RQ *RQ_TUPLELIST;
struct RQ {
    char Race[30];
    char Qualifier[30];
    RQ_TUPLELIST Next;
};

typedef RQ_TUPLELIST RQHASHTABLE[1009];


unsigned int hashRQStringtoHash(char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = hash * 31 + *str++;
    }
    return hash;
}

int hashRQ(char *race, char *qualifier) {
    unsigned int hashRace=hashRQStringtoHash(race);
    unsigned int hashQualifier=hashRQStringtoHash(qualifier);

    return (hashRace + hashQualifier) % 1009;
}

void deleteRQ(char* Race, char* Qualifier, RQHASHTABLE table) {
    // Determine whether to search a specific bucket or all buckets
    int start = (Race != NULL && Qualifier!= NULL) ? hashRQ(Race, Qualifier) : 0;
    int end = (Race != NULL && Qualifier !=NULL) ? start + 1 : 1009;

    for (int i = start; i < end; i++) {
        RQ_TUPLELIST temp = table[i];
        RQ_TUPLELIST prev = NULL;

        while (temp != NULL) {
            int match = 1;

            // Check for matching attributes (or ignore if unspecified)

            if (Race != NULL && strcmp(temp->Race, Race) != 0) {
                match = 0;
            }
            if (Qualifier != NULL && strcmp(temp->Qualifier, Qualifier) != 0) {
                match = 0;
            }


            // If a matching tuple is found, delete it
            if (match) {
                if (prev == NULL) {
                    // If it's the first element in the chain
                    table[i] = temp->Next;
                } else {
                    // Bypass the current element
                    prev->Next = temp->Next;
                }
                RQ_TUPLELIST toDelete = temp;
                temp = temp->Next;
                free(toDelete);  // Free the memory
                return;  // Return after deleting one match
            }

            prev = temp;
            temp = temp->Next;
        }
    }

    printf("Tuple not found\n");
}

RQ_TUPLELIST lookupRQ(char* Race, char* Qualifier, RQHASHTABLE table) {
    RQ_TUPLELIST resultHead = NULL;  // Head of the result linked list
    RQ_TUPLELIST resultTail = NULL;  // Tail pointer for efficient appending

    // Search within a single bucket if PId is specified
    if (Race != NULL && Qualifier != NULL) {
        unsigned int index = hashRQ(Race, Qualifier);
        RQ_TUPLELIST temp = table[index];

        while (temp != NULL) {
            int match = 1;

            // Check matching attributes
            if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                match = 0;
            }
            if (Qualifier != NULL && (strcmp(temp->Qualifier, Qualifier) != 0)) {
                match = 0;
            }

            if (match) {
                // Allocate memory for a new node
                RQ_TUPLELIST newNode = malloc(sizeof(*newNode));
                if (newNode == NULL) {
                    perror("Failed to allocate memory for result node");
                    return resultHead;
                }
                *newNode = *temp;  // Copy the tuple
                newNode->Next = NULL;

                // Append to the result list
                if (resultHead == NULL) {
                    resultHead = newNode;
                    resultTail = newNode;
                } else {
                    resultTail->Next = newNode;
                    resultTail = newNode;
                }
            }

            temp = temp->Next;  // Move to the next tuple in the list
        }
    } else {
        // Search all buckets if PId is unspecified
        for (int i = 0; i < 1009; i++) {
            RQ_TUPLELIST temp = table[i];


            while (temp != NULL) {
                int match = 1;

                // Check matching attributes
                if (Race != NULL && (strcmp(temp->Race, Race) != 0)) {
                    match = 0;
                }
                if (Qualifier != NULL && (strcmp(temp->Qualifier, Qualifier) != 0)) {
                    match = 0;
                }


                if (match) {
                    // Allocate memory for a new node
                    RQ_TUPLELIST newNode = malloc(sizeof(*newNode));
                    if (newNode == NULL) {
                        perror("Failed to allocate memory for result node");
                        return resultHead;
                    }
                    *newNode = *temp;  // Copy the tuple
                    newNode->Next = NULL;

                    // Append to the result list
                    if (resultHead == NULL) {
                        resultHead = newNode;
                        resultTail = newNode;
                    } else {
                        resultTail->Next = newNode;
                        resultTail = newNode;
                    }
                }

                temp = temp->Next;  // Move to the next tuple in the list
            }
        }
    }
    return resultHead;  // Return the head of the result linked list
}

void insertRQ(char* Race, char* Qualifier, RQHASHTABLE table) {
    unsigned int index = hashRQ(Race, Qualifier);
    // Check if the tuple already exists in the hash table (no duplicates)
    if (lookupRQ(Race, Qualifier, table) != NULL) {
        return;  // Duplicate found, do not insert
    }

    // Create a new tuple (PNCZ record)
    RQ_TUPLELIST newTuple = (RQ_TUPLELIST)malloc(sizeof(struct RQ));
    if (newTuple == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    strncpy(newTuple->Race, Race, sizeof(newTuple->Race) - 1);
    strncpy(newTuple->Qualifier, Qualifier, sizeof(newTuple->Qualifier) - 1);

    // Insert the tuple into the hash table at the hashed index
    if (table[index] == NULL) {
        table[index] = newTuple;
    } else {
        // Collision: Use chaining to handle it
        RQ_TUPLELIST temp = table[index];
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = newTuple;
    }
}

void printPNCZ(PNCZHASHTABLE table) {
    // Iterate over each index of the hash table
    for (int i = 0; i < 1009; i++) {
        PNCZ_TUPLELIST current = table[i];
        if (current != NULL) {
            //printf("Index %d:\n", i);
            // Traverse the linked list at this index
            while (current != NULL) {
                printf("PId: %d, Name: %s, City: %s, Zip: %d\n", current->PId, current->Name, current->City, current->Zip);
                current = current->Next;  // Move to the next tuple
            }
        }
    }
}
void printRPT(RPTHASHTABLE table) {
    // Iterate over each index of the hash table
    for (int i = 0; i < 1009; i++) {
        RPT_TUPLELIST current = table[i];
        if (current != NULL) {
            //printf("Index %d:\n", i);
            // Traverse the linked list at this index
            while (current != NULL) {
                printf("Race: %s, PId: %d, Time: %s,\n", current->Race, current->PId, current->Time);
                current = current->Next;  // Move to the next tuple
            }
        }
    }
}

void printRD(RDHASHTABLE table) {
    // Iterate over each index of the hash table
    for (int i = 0; i < 1009; i++) {
        RD_TUPLELIST current = table[i];
        if (current != NULL) {
            //printf("Index %d:\n", i);
            // Traverse the linked list at this index
            while (current != NULL) {
                printf("Race: %s, Date: %s,\n", current->Race, current->Date);
                current = current->Next;  // Move to the next tuple
            }
        }
    }
}

void printRS(RSHASHTABLE table) {
    // Iterate over each index of the hash table
    for (int i = 0; i < 1009; i++) {
        RS_TUPLELIST current = table[i];
        if (current != NULL) {
            //printf("Index %d:\n", i);
            // Traverse the linked list at this index
            while (current != NULL) {
                printf("Race: %s, Sponsor: %s,\n", current->Race, current->Sponsor);
                current = current->Next;  // Move to the next tuple
            }
        }
    }
}

void printRQ(RQHASHTABLE table) {
    // Iterate over each index of the hash table
    for (int i = 0; i < 1009; i++) {
        RQ_TUPLELIST current = table[i];
        if (current != NULL) {
            //printf("Index %d:\n", i);
            // Traverse the linked list at this index
            while (current != NULL) {
                printf("Race: %s, Qualifier: %s,\n", current->Race, current->Qualifier);
                current = current->Next;  // Move to the next tuple
            }
        }
    }
}

void new_PNCZ(PNCZHASHTABLE table) {
    insertPNCZ(67815, "E. Allen", "Clarkson", 14642, table);
    insertPNCZ(37435, "J. Thomas", "Churchville", 14643, table);
    insertPNCZ(41222, "H. Evans", "North Gates", 14621, table);
    insertPNCZ(31444, "E. Allen", "Pittsford", 14559, table);
    insertPNCZ(89602, "J. Thomas", "Hamlin", 14651, table);
    insertPNCZ(69441, "O. Price", "Hamlin", 14506, table);

}

void new_RPT(RPTHASHTABLE table) {
    insertRPT("UTri", 69441, "01:45:12", table);
    insertRPT("CSC Marathon", 31444, "01:22:22", table);
    insertRPT("GVP Classic", 89602, "01:52:26", table);
    insertRPT("CSC Marathon", 67815, "00:32:32", table);
    insertRPT("Buffalo Stampede", 41222, "01:53:37", table);
    insertRPT("GVP Classic", 37435, "01:20:23", table);

}

void new_RD(RDHASHTABLE table) {
    insertRD("RocRace", "2023-07-27", table);
    insertRD("Buffalo Stampede", "2023-05-16", table);
    insertRD("UTri", "2023-11-02", table);
    insertRD("GVP Classic", "2023-05-16", table);
    insertRD("CSC Marathon", "2023-11-11", table);

}
void new_RS(RSHASHTABLE table) {
    insertRS("Buffalo Stampede", "Sadida", table);
    insertRS("CSC Marathon", "Psyke", table);
    insertRS("CSC Marathon", "URMC Ortho", table);
    insertRS("GVP Classic", "LizardAde", table);
    insertRS("Buffalo Stampede", "Run Club", table);
    insertRS("RocRace", "Crooks", table);

}

void new_RQ(RQHASHTABLE table) {
    insertRQ("RocRace", "Buffalo Stampede", table);
    insertRQ("GVP Classic", "CSC Marathon", table);
    insertRQ("GVP Classic", "RocRace", table);

}


//part 2

// (1) for each tuple t in StudentId-Name-Address-Phone do
// (2) if t has “C. Brown” in its Name component then begin
// (3) let i be the StudentId component of tuple t;
// (4) for each tuple s in Course-StudentId-Grade do
// (5) if s has Course component “CS101” and
// StudentId component i then
// (6) print the Grade component of tuple s;
// end
// Fig. 8.8. Finding the grade of C. Brown in CS101.

/*
*Write a function to answer the query “What time did Name get in Race?”
*which is similar to the one described in FOCS Section 8.6 “Navigation
*Among Relations.” The code for your function MUST look like the pseudocode
*in FOCS Fig. 8.8 or 8.9. (I recommend using the pseudocode as comments in
*your code.) Demonstrate this functionality with a “Read-Eval-Print Loop” or
*“REPL”: ask the user for the query parameters Name and Race, perform the
*query, print the results informatively, until the user says to stop.
 */
//In PNCZ, there is a name column value. Check the corresponding PId column value(s).
//Go to RPT, locate the PId value(s) you found in PNCZ. For each PId values, locate the
//tuples that specify the Race(s) for each PId value and chck the corresponding time value(s).
// (1) for each tuple t in PNCZ do
// (2)  if t has “[SPECIFIED NAME]” in its Name component then begin
// (3)      let i be the PId component of tuple t;
// (4)          for each tuple s in RPT do
// (5)              if s has Race component [SPECIFIED RACE] and PId component i then
// (6)                  print the Time component of tuple s;
//      end



//In PNCZ, there is a name column value. Check the corresponding PId column value(s).
//Go to RPT, locate the PId value(s) you found in PNCZ. For each PId values, locate the
//tuples that specify the Race(s) for each PId value and chck the corresponding time value(s).
// (1) for each tuple t in PNCZ do
// (2)  if t has “[SPECIFIED NAME]” in its Name component then begin
// (3)      let i be the PId component of tuple t;
// (4)          for each tuple s in RPT do
// (5)              if s has Race component [SPECIFIED RACE] and PId component i then
// (6)                  print the Time component of tuple s;
//      end

/*
void queryTimeNameRace(char* Name, char* Race) {
    PNCZHASHTABLE PNCZ2 = {NULL};
    new_PNCZ(PNCZ2);
    //printPNCZ(PNCZ2);

    RPTHASHTABLE RPT2 = {NULL};
    new_RPT(RPT2);
    //printRPT(RPT2);
    // Step 1: Search for the participant in the PNCZ table by iterating through all buckets
    int tupleFound = 0;

    for (int i = 0; i < 1009; i++) {
        PNCZ_TUPLELIST pTuple = PNCZ2[i];
        while (pTuple != NULL) {
            if (strcmp(pTuple->Name, Name) == 0) {
                int PId = pTuple->PId; // Found the participant's PId

                // Step 2: Use PId to look up the RPT table
                int pidIndex = hashRPT(PId, Race);
                RPT_TUPLELIST rTuple = RPT2[pidIndex];

                while (rTuple != NULL) {
                    if (rTuple->PId == PId && strcmp(rTuple->Race, Race) == 0) {
                        // Found the matching Race and PId in RPT
                        printf("Time for %s in %s: %s\n", Name, Race, rTuple->Time);
                        tupleFound = 1;
                        //return;
                    }
                    rTuple = rTuple->Next;
                } //printf("yay");
            }
            pTuple = pTuple->Next;
        }
    }

    // If no match is found
    if (tupleFound==0) {
        if (strlen(Name) == 0) printf("You did not provide a value for name %s\n", Name);
        if (strlen(Race) == 0) printf("You did not provide a value for race %s\n", Race);
        printf("No record found for %s in race %s.\n", Name, Race);


    }
}
*/

void queryTimeNameRace(char* Name, char* Race) {
    PNCZHASHTABLE PNCZ2 = {NULL};
    new_PNCZ(PNCZ2);

    RPTHASHTABLE RPT2 = {NULL};
    new_RPT(RPT2);

    int tupleFound = 0; // Flag to track if any match was found

    // Treat empty input as unspecified (equivalent to NULL)
    /*
    if (Name != NULL && strlen(Name) == 0) {
        Name = NULL;
    }
    if (Race != NULL && strlen(Race) == 0) {
        Race = NULL;
    }
*/
    // Step 1: Iterate through all buckets in the PNCZ table
    for (int i = 0; i < 1009; i++) {
        PNCZ_TUPLELIST pTuple = PNCZ2[i];
        while (pTuple != NULL) {
            // If Name is specified, ensure it matches
            if (strcmp(pTuple->Name, Name) == 0) {
                int PId = pTuple->PId;
                // Step 2: Use PId to look up the RPT table
                for (int j = 0; j < 1009; j++) {
                    RPT_TUPLELIST rTuple = RPT2[j];
                    while (rTuple != NULL) {
                        if (rTuple->PId == PId && strcmp(rTuple->Race, Race) == 0) {
                            // Found the matching Race and PId in RPT
                            printf("Time for %s in %s: %s\n", Name, Race, rTuple->Time);
                            tupleFound = 1;
                            //return;
                        }
                        rTuple = rTuple->Next;
                    }
                }
            }
            pTuple = pTuple->Next;
        }
    }

    // If no match is found
    if (tupleFound==0) {
        if (strlen(Name) == 0) printf("You did not provide a value for name %s\n", Name);
        if (strlen(Race) == 0) printf("You did not provide a value for race %s\n", Race);
        printf("No record found for %s in race %s.\n", Name, Race);
    }
}

void queryDateNameSponsor(const char* Name, const char* Sponsor) {
    /*if (Name == NULL || Sponsor == NULL) {
        printf("Name and Sponsor must be provided.\n");
        return;
    }
*/
    PNCZHASHTABLE PNCZ2 = {NULL};
    new_PNCZ(PNCZ2);

    RPTHASHTABLE RPT2 = {NULL};
    new_RPT(RPT2);

    RSHASHTABLE RS2 = {NULL};
    new_RS(RS2);

    RDHASHTABLE RD2 = {NULL};
    new_RD(RD2);

    int tupleFound = 0; // Flag to track if any matches are found

    // Step 1: Find all PIds for Name
    int pIds[100]; // To store all matching PIds
    int pIdCount = 0;

    for (int i = 0; i < 1009; i++) {
        PNCZ_TUPLELIST pTuple = PNCZ2[i];
        while (pTuple != NULL) {
            if (strcmp(pTuple->Name, Name) == 0) {
                pIds[pIdCount++] = pTuple->PId;
            }
            pTuple = pTuple->Next;
        }
    }
/*
    if (pIdCount == 0) {
        printf("No participant found with name \"%s\".\n", Name);
       // return;
    }
    */


    // Step 2: Find Race values for each PId in RPT
    char* races[100]; // To store race names
    int raceCount = 0;

    for (int i = 0; i < 1009; i++) {
        RPT_TUPLELIST rTuple = RPT2[i];
        while (rTuple != NULL) {
            for (int j = 0; j < pIdCount; j++) {
                if (rTuple->PId == pIds[j]) {
                    races[raceCount++] = rTuple->Race;
                }
            }
            rTuple = rTuple->Next;
        }
    }
/*
    if (raceCount == 0) {
        printf("No races found for \"%s\".\n", Name);
        //return;
    }
    */


    // Step 3: Find races sponsored by Sponsor in RS
    char* sponsoredRaces[100]; // To store sponsored race names
    int sponsoredCount = 0;

    for (int i = 0; i < 1009; i++) {
        RS_TUPLELIST rsTuple = RS2[i];
        while (rsTuple != NULL) {
            for (int j = 0; j < raceCount; j++) {
                if (strcmp(rsTuple->Race, races[j]) == 0 && strcmp(rsTuple->Sponsor, Sponsor) == 0) {
                    sponsoredRaces[sponsoredCount++] = rsTuple->Race;
                }
            }
            rsTuple = rsTuple->Next;
        }
    }

    //if (raceCount==0 || sponsoredCount == 0 || pIdCount == 0) {
/*
    if (sponsoredCount == 0 ) {
        printf("No races sponsored by \"%s\" found for \"%s\".\n", Sponsor, Name);
        //return;
    }
    */

    // Step 4: Find dates for the sponsored races in RD
    //char* printedRaces[100];
    //int printedCount = 0;
    for (int i = 0; i < 1009; i++) {
        RD_TUPLELIST rdTuple = RD2[i];
        while (rdTuple != NULL) {
            for (int j = 0; j < sponsoredCount; j++) {
                if (strcmp(rdTuple->Race, sponsoredRaces[j]) == 0) {
                    //int alreadyPrinted = 0;
                    //for (int k = 0; k < printedCount; k++) {
                    //    if (strcmp(printedRaces[k], rdTuple->Race) == 0) {
                    //        alreadyPrinted = 1;
                    //        break;
                    //    }
                    //}
                    //if (!alreadyPrinted) {
                        // Add to printedRaces and print
                    //    printedRaces[printedCount++] = rdTuple->Race;
                        printf("Date for \"%s\" in race \"%s\" sponsored by \"%s\": %s\n",
                               Name, rdTuple->Race, Sponsor, rdTuple->Date);
                        tupleFound = 1;
                    //}
                }
            }
            rdTuple = rdTuple->Next;
        }
    }

    if (tupleFound==0) {
        if (strlen(Name) == 0) printf("You did not provide a value for name %s\n", Name);
        if (strlen(Sponsor) == 0) printf("You did not provide a value for sponsor %s\n", Sponsor);
        printf("No tuples found\n");
    }
}

/*

*“Where is C. Brown
at 9AM on Mondays?”
a) In step (1), we can use an index on the Name component of the
StudentId-Name-Address-Phone
relation to get the student ID of C. Brown in O(1) average time.
b) In step (2), we can take advantage of an index on the StudentId component of
Course-StudentId-Grade to get in O(k) time all the courses C. Brown is taking,
if he is taking k courses.
c) In step (3), we can take advantage of an index on Course in the
Course-Day-Hour
relation to find all the meetings of the k courses from step (2) in average time
proportional to the sum of the numbers of meetings of these courses.
d) In step (4), we can take advantage of an index on Course for the Course-Room
relation.


1. Find the student ID for C. Brown, using the StudentId-Name-Address-Phone
relation for C. Brown. Let this ID number be i.
2. Look up in the Course-StudentId-Grade relation all tuples with StudentId component i. Let {c1, . . . , ck} be the set of Course values in these tuples.
3. In the Course-Day-Hour relation, look for tuples with Course component ci,
that is, one of the courses found in step (2). There should be at most one that
has both “M” in the Day component and “9AM” in the Hour component.
4. If a course c is found in step (3), then look up in the Course-Room relation
the room in which course c meets. That is where C. Brown will be found on
Mondays at 9AM, assuming that he hasn’t decided to take a long weekend.

 *2. Write a function to answer the query “On what date(s) did Name run a
*race sponsored by Sponsor?” The code for your function MUST follow the
*model shown in FOCS Fig. 8.10 (described starting on p. 426), also seen in
*class. You may use indexes to improve performance on this query, but it is
*not required. Demonstrate this functionality with a REPL also.
*PNCZ has name and PId > RPT has PId and race > RS has Race and Sponsor > RD has Race and Date
*
1. Find the PId for [Name] using PNCZ relation for [Name]. Let this ID number be i.
2. Lookup in the RPT relation all tuples with studentId component i. Let {c1,...ck} be the set of Race values in these tuples.
3. In the RS relation, look for tuples with Race component ci (one of the races found in step (2).
4. If Races ci are found in step 3, then lookup in RD the date(s) in which Races ci take place.
*
 */

void REPL_Name_Race() {
    char nameInput[200];  // Fixed-size buffer for name input
    char raceInput[200];  // Fixed-size buffer for race input

    while (1) {
        // Prompt for name input
        printf("Enter name (\"quit\" to quit): ");
        fgets(nameInput, sizeof(nameInput), stdin);
        nameInput[strcspn(nameInput, "\n")] = '\0';  // Remove trailing newline

        // Check if nameInput is "quit"
        if (strcmp(nameInput, "quit") == 0) {
            break;
        }

        // Prompt for race input
        printf("Enter race name (\"quit\" to quit): ");
        fgets(raceInput, sizeof(raceInput), stdin);
        raceInput[strcspn(raceInput, "\n")] = '\0';  // Remove trailing newline

        // Check if raceInput is "quit"
        if (strcmp(raceInput, "quit") == 0) {
            break;
        }

        // Call your query function with the inputs
        queryTimeNameRace(nameInput, raceInput);
    }

    printf("Exiting the program.\n");
}

void REPL_Date_Name_Sponsor() {
    char nameInput[200];
    char sponsorInput[200];

    while (1) {
        // Prompt for name input
        printf("Enter name (\"quit\" to quit): ");
        fgets(nameInput, sizeof(nameInput), stdin);
        nameInput[strcspn(nameInput, "\n")] = '\0';  // Remove trailing newline

        // Check if nameInput is "quit"
        if (strcmp(nameInput, "quit") == 0) {
            break;
        }

        // Prompt for race input
        printf("Enter sponsor name (\"quit\" to quit): ");
        fgets(sponsorInput, sizeof(sponsorInput), stdin);
        sponsorInput[strcspn(sponsorInput, "\n")] = '\0';  // Remove trailing newline

        // Check if raceInput is "quit"
        if (strcmp(sponsorInput, "quit") == 0) {
            break;
        }

        // Call your query function with the inputs
        queryDateNameSponsor(nameInput, sponsorInput);
    }

    printf("Exiting the program.\n");
}
//part 3 functions start

RPTHASHTABLE* select_RPT_Race(RPTHASHTABLE table, char* Race) {
    // Dynamically allocate the result hash table
    RPTHASHTABLE* result = (RPTHASHTABLE*)malloc(sizeof(RPTHASHTABLE));
    if (!result) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the result table
    for (int i = 0; i < 1009; i++) {
        (*result)[i] = NULL;
    }

    for (int i = 0; i < 1009; i++) {
        RPT_TUPLELIST temp = table[i];
        while (temp != NULL) {
            if (strcmp(temp->Race, Race) == 0) {
                // Allocate memory for a new tuple
                RPT_TUPLELIST newTuple = (RPT_TUPLELIST)malloc(sizeof(struct RPT));
                if (!newTuple) {
                    perror("Memory allocation failed");
                    exit(EXIT_FAILURE);
                }

                // Copy data
                strcpy(newTuple->Race, temp->Race);
                newTuple->PId = temp->PId;
                strcpy(newTuple->Time, temp->Time);
                newTuple->Next = NULL;

                // Insert into result table
                int hashIndex = temp->PId % 1009;
                newTuple->Next = (*result)[hashIndex];
                (*result)[hashIndex] = newTuple;
            }
            temp = temp->Next;
        }
    }

    return result;
}


///*
RPT_Projection_TUPLELIST project_RPT_PId(RPTHASHTABLE* table) {

    RPT_Projection_TUPLELIST newRelation = NULL; // Head of the projected relation
    RPT_Projection_TUPLELIST tail = NULL;       // Tail pointer for efficient appending

    // Iterate through each bucket in the hash table
    for (int i = 0; i < 1009; i++) {
        RPT_TUPLELIST temp = (*table)[i];  // Access the linked list in the current bucket

        while (temp != NULL) {
            //printf("Checking PId: %d\n", temp->PId);  // Debug input relation traversal

            // Check for duplicates in the new relation
            RPT_Projection_TUPLELIST check = newRelation;
            int duplicate = 0;

            while (check != NULL) {
                if (check->PId == temp->PId) {
                    printf("Duplicate found: %d\n", temp->PId);  // Debug duplicate check
                    duplicate = 1;
                    break;
                }
                check = check->Next;
            }

            if (!duplicate) {
                // Create a new tuple
                RPT_Projection_TUPLELIST newTuple = (RPT_Projection_TUPLELIST)malloc(sizeof(struct RPT_Projection));
                if (!newTuple) {
                    perror("Memory allocation failed");
                    exit(EXIT_FAILURE);
                }

                newTuple->PId = temp->PId;
                newTuple->Next = NULL;

                // Append the new tuple to the end of the newRelation list
                if (newRelation == NULL) {
                    // If the list is empty, initialize it
                    newRelation = newTuple;
                    tail = newTuple; // Update the tail
                } else {
                    // Append to the end of the list
                    tail->Next = newTuple;
                    tail = newTuple; // Update the tail
                }

                //printf("Added PId: %d\n", newTuple->PId);  // Debug successful insertion
            }

            temp = temp->Next;  // Move to the next tuple in the bucket
        }
    }

    return newRelation;
}
//*/
/*
RPT_Projection_HASHTABLE* project_RPT_PId(RPTHASHTABLE* table) {
    RPT_Projection_HASHTABLE* resultTable = (RPT_Projection_HASHTABLE*)malloc(sizeof(RPT_Projection_HASHTABLE));

    if (!resultTable) {
        perror("Memory allocation failed for result table");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < 1009; i++) {
        (*resultTable)[i] = NULL;
    }

    //RPT_Projection_TUPLELIST newRelation = NULL; // Head of the projected relation
    //RPT_Projection_TUPLELIST tail = NULL;       // Tail pointer for efficient appending

    // Iterate through each bucket in the hash table
    for (int i = 0; i < 1009; i++) {
        (*resultTable)[i] = NULL;  // Access the linked list in the current bucket
    }
    for (int i = 0; i < 1009; i++) {
        RPT_Projection_TUPLELIST temp = (*table)[i];  // Access the list at index i in the original table

        while (temp != NULL) {
            // Check for duplicates in the new result table
            RPT_Projection_TUPLELIST check = (*resultTable)[temp->PId];
            int duplicate = 0;

            // Traverse the list to check for duplicates
            while (check != NULL) {
                if (check->PId == temp->PId) {
                    printf("Duplicate found: %d\n", temp->PId);  // Debug duplicate check
                    duplicate = 1;
                    break;
                }
                check = check->Next;
            }

            // If no duplicate, add the new tuple to the result table
            if (!duplicate) {
                RPT_Projection_TUPLELIST newTuple = (RPT_Projection_TUPLELIST)malloc(sizeof(struct RPT_Projection));
                if (!newTuple) {
                    perror("Memory allocation failed");
                    exit(EXIT_FAILURE);
                }

                newTuple->PId = temp->PId;
                newTuple->Next = (*resultTable)[temp->PId];  // Insert at the head of the list
                (*resultTable)[temp->PId] = newTuple;  // Update the bucket to point to the new tuple
            }

            temp = temp->Next;  // Move to the next element in the linked list
        }
    }
    return resultTable;
}
*/
/*
RPT_Projection_HASHTABLE* project_RPT_PId(RPTHASHTABLE* table) {
    // Dynamically allocate memory for the result hash table
    RPT_Projection_HASHTABLE* resultTable = (RPT_Projection_HASHTABLE*)malloc(sizeof(RPT_Projection_HASHTABLE));
    if (!resultTable) {
        perror("Memory allocation failed for result table");
        exit(EXIT_FAILURE);
    }

    // Initialize the result table by setting all buckets to NULL
    for (int i = 0; i < 1009; i++) {
        (*resultTable)[i] = NULL;
    }

    // Iterate over each bucket in the original hash table
    for (int i = 0; i < 1009; i++) {
        RPT_TUPLELIST temp = (*table)[i];  // Get the linked list for the current bucket in the original table

        while (temp != NULL) {  // Loop through all tuples in the current bucket
            // Check for duplicates in the new hash table bucket based on PId
            RPT_Projection_TUPLELIST check = (*resultTable)[temp->PId];  // Look in the appropriate bucket of resultTable
            int duplicate = 0;

            // If there's already a tuple with the same PId in the bucket, skip adding it
            while (check != NULL) {
                if (check->PId == temp->PId) {
                    duplicate = 1;
                    break;  // If a duplicate is found, exit the inner loop
                }
                check = check->Next;
            }

            if (!duplicate) {
                // Create a new tuple for the projected relation
                RPT_Projection_TUPLELIST newTuple = (RPT_Projection_TUPLELIST)malloc(sizeof(RPT_Projection));
                if (!newTuple) {
                    perror("Memory allocation failed for new tuple");
                    exit(EXIT_FAILURE);
                }

                newTuple->PId = temp->PId;
                newTuple->Next = NULL;

                // Insert the new tuple into the appropriate bucket in the result table
                newTuple->Next = (*resultTable)[temp->PId];  // Insert at the head of the list for simplicity
                (*resultTable)[temp->PId] = newTuple;  // Update the bucket to point to the new tuple
            }

            temp = temp->Next;  // Move to the next tuple in the original bucket
        }
    }

    return resultTable;  // Return the populated result hash table
}
*/
RDRS_Join_HASHTABLE* join_RD_RS(RDHASHTABLE* RD, RSHASHTABLE* RS) {
    // Dynamically allocate memory for the result hash table
    RDRS_Join_HASHTABLE* resultTable = (RDRS_Join_HASHTABLE*)malloc(sizeof(RDRS_Join_HASHTABLE));
    if (!resultTable) {
        perror("Memory allocation failed for result table");
        exit(EXIT_FAILURE);
    }

    // Initialize the hash table (set all buckets to NULL)
    for (int i = 0; i < 1009; i++) {
        (*resultTable)[i] = NULL;
    }

    // Iterate through each bucket in RD
    for (int i = 0; i < 1009; i++) {
        RD_TUPLELIST rdTuple = (*RD)[i];  // Get the first tuple in the current bucket of RD

        while (rdTuple != NULL) {  // Loop through the RD tuples in the current bucket
            // Iterate through each bucket in RS
            for (int j = 0; j < 1009; j++) {
                RS_TUPLELIST rsTuple = (*RS)[j];  // Get the first tuple in the current bucket of RS

                while (rsTuple != NULL) {  // Loop through the RS tuples in the current bucket
                    // Check if the Race attributes match
                    if (strcmp(rdTuple->Race, rsTuple->Race) == 0) {
                        // Allocate memory for the new joined tuple
                        RDRS_Join_TUPLELIST newTuple = (RDRS_Join_TUPLELIST)malloc(sizeof(struct RDRS_Join));
                        if (!newTuple) {
                            perror("Memory allocation failed for new joined tuple");
                            exit(EXIT_FAILURE);
                        }

                        // Set the attributes for the new joined tuple
                        strcpy(newTuple->Race, rdTuple->Race);
                        strcpy(newTuple->Date, rdTuple->Date);  // Assuming Date is part of RD
                        strcpy(newTuple->Sponsor, rsTuple->Sponsor);  // Assuming Sponsor is part of RS
                        newTuple->Next = NULL;

                        // Hash the Race attribute to find the appropriate bucket
                        int hashIndex = hashRDRS(newTuple->Race);  // Hash the Race attribute

                        // Insert the new tuple into the corresponding bucket in the result hash table
                        newTuple->Next = (*resultTable)[hashIndex];
                        (*resultTable)[hashIndex] = newTuple;

                        // Debug print to ensure proper insertion
                        //printf("Inserted: %s, %s, %s into hash table bucket %d\n", newTuple->Race, newTuple->Date, newTuple->Sponsor, hashIndex);
                    }

                    rsTuple = rsTuple->Next;  // Move to the next tuple in RS
                }
            }

            rdTuple = rdTuple->Next;  // Move to the next tuple in RD
        }
    }

    return resultTable;  // Return the populated hash table of joined tuples
}



RDRS_Join_HASHTABLE* select_RDRS_Date(RDRS_Join_HASHTABLE table, char* Date) {
    // Dynamically allocate the result hash table
    RDRS_Join_HASHTABLE* result = (RDRS_Join_HASHTABLE*)malloc(sizeof(RDRS_Join_HASHTABLE));
    if (!result) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the result table
    for (int i = 0; i < 1009; i++) {
        (*result)[i] = NULL;
    }

    for (int i = 0; i < 1009; i++) {
        RDRS_Join_TUPLELIST temp = table[i];
        while (temp != NULL) {
            if (strcmp(temp->Date, Date) == 0) {
                // Allocate memory for a new tuple
                RDRS_Join_TUPLELIST newTuple = (RDRS_Join_TUPLELIST)malloc(sizeof(struct RDRS_Join));
                if (!newTuple) {
                    perror("Memory allocation failed");
                    exit(EXIT_FAILURE);
                }

                // Copy data
                strcpy(newTuple->Race, temp->Race);
                strcpy(newTuple->Date, temp->Date);
                //newTuple->PId = temp->PId;
                strcpy(newTuple->Sponsor, temp->Sponsor);
                newTuple->Next = NULL;

                // Insert into result table
                //int hashIndex = temp->PId % 1009;
                unsigned int hashIndex = hashRDRS(temp->Date);
                newTuple->Next = (*result)[hashIndex];
                (*result)[hashIndex] = newTuple;
            }
            temp = temp->Next;
        }
    }

    return result;
}

RDRS_Multi_TUPLELIST project_RDRS_Sponsor(RDRS_Join_HASHTABLE* table) {

    RDRS_Multi_TUPLELIST newRelation = NULL; // Head of the projected relation
    RDRS_Multi_TUPLELIST tail = NULL;       // Tail pointer for efficient appending

    // Iterate through each bucket in the hash table
    for (int i = 0; i < 1009; i++) {
        RDRS_Join_TUPLELIST temp = (*table)[i];  // Access the linked list in the current bucket

        while (temp != NULL) {
            //printf("Checking PId: %d\n", temp->PId);  // Debug input relation traversal

            // Check for duplicates in the new relation
            RDRS_Multi_TUPLELIST check = newRelation;
            int duplicate = 0;

            while (check != NULL) {
                if (check->Sponsor == temp->Sponsor) {
                    //printf("Duplicate found: %d\n", temp->Sponsor);  // Debug duplicate check
                    duplicate = 1;
                    break;
                }
                check = check->Next;
            }

            if (!duplicate) {
                // Create a new tuple
                RDRS_Multi_TUPLELIST newTuple = (RDRS_Multi_TUPLELIST)malloc(sizeof(struct RDRS_Multi));
                if (!newTuple) {
                    perror("Memory allocation failed");
                    exit(EXIT_FAILURE);
                }

                strcpy(newTuple->Sponsor, temp->Sponsor);
                newTuple->Next = NULL;

                // Append the new tuple to the end of the newRelation list
                if (newRelation == NULL) {
                    // If the list is empty, initialize it
                    newRelation = newTuple;
                    tail = newTuple; // Update the tail
                } else {
                    // Append to the end of the list
                    tail->Next = newTuple;
                    tail = newTuple; // Update the tail
                }

                //printf("Added PId: %d\n", newTuple->PId);  // Debug successful insertion
            }

            temp = temp->Next;  // Move to the next tuple in the bucket
        }
    }

    return newRelation;
}
//part 3 functions end

int main(void) {
    //part 1 starts
    printf("PNCZ\n");
    PNCZHASHTABLE PNCZ1 = {NULL};
    new_PNCZ(PNCZ1);
    printPNCZ(PNCZ1);

    printf("RPT\n");
    RPTHASHTABLE RPT1 = {NULL};
    new_RPT(RPT1);
    printRPT(RPT1);

    printf("RD\n");
    RDHASHTABLE RD1 = {NULL};
    new_RD(RD1);
    printRD(RD1);

    printf("RS\n");
    RSHASHTABLE RS1 = {NULL};
    new_RS(RS1);
    printRS(RS1);

    printf("RQ\n");
    RQHASHTABLE RQ1 = {NULL};
    new_RQ(RQ1);
    printRQ(RQ1);

    /*

    (a) lookup (⟨“CSC Marathon”, 67815, ∗⟩, Race-PId-Time)
    (b) lookup (⟨∗, “J. Thomas”, ∗, ∗⟩, PId-Name-City-Zip)
    (c) lookup(⟨“CSC Marathon”, “GVP Classic”⟩, Race-Qualifier)
    (d) delete (⟨“UTri”, “2023-11-02”⟩, Race-Date)
    (e) delete(⟨“GVPClassic”,“McDavid’s”⟩,Race-Sponsor)
    (f) delete(⟨∗,“LizardAde”⟩,Race-Sponsor)
    (g) insert(⟨“GVP Classic”,“Newbie Classic”⟩,Race-Qualifier)
    (h) insert(⟨“GVP Classic”,“CSC Marathon”⟩,Race-Qualifier)
    */
    printf("Calling lookup for ⟨“CSC Marathon”, 67815, ∗⟩ on Race-PId_Time Table\n");
    RPT_TUPLELIST lookupTuple= lookupRPT("CSC Marathon", 67815, NULL, RPT1);
    printf("Result:\n");
    while (lookupTuple != NULL) {
        printf("(%s, %d, %s)\n", lookupTuple->Race, lookupTuple->PId, lookupTuple->Time);
        lookupTuple = lookupTuple->Next;  // Move to the next node
    }

    printf("Calling lookup for ⟨∗, “J. Thomas”, ∗, ∗⟩ on PId-Name-City-Zip Table\n");
    PNCZ_TUPLELIST lookupTuple2= lookupPNCZ(-1, "J. Thomas", NULL, -1, PNCZ1);
    printf("Result:\n");
    while (lookupTuple2 != NULL) {
        printf("(%d, %s, %s, %d)\n", lookupTuple2->PId, lookupTuple2->Name, lookupTuple2->City, lookupTuple2->Zip);
        lookupTuple2 = lookupTuple2->Next;  // Move to the next node
    }

    printf("Calling lookup for ⟨“CSC Marathon”, “GVP Classic”⟩ on Race-Qualifier Table\n");
    RQ_TUPLELIST lookupTuple3One= lookupRQ("CSC Marathon", "GVP Classic", RQ1);
    printf("Result:\n");
    if (lookupTuple3One == NULL) {
        printf("No Tuples Found\n");
    } else {
        while (lookupTuple3One != NULL) {
            printf("(%s, %s)\n", lookupTuple3One->Race, lookupTuple3One->Qualifier);
            lookupTuple3One = lookupTuple3One->Next;  // Move to the next node
        }
    }

    printf("Calling lookup for ⟨“GVP Classic”, “CSC Marathon”⟩ on Race-Qualifier Table (Just in case the previous query was Prof Ferguson's mistake)\n");
    RQ_TUPLELIST lookupTuple3Two= lookupRQ("GVP Classic", "CSC Marathon", RQ1);
    printf("Result:\n");
    if (lookupTuple3Two == NULL) {
        printf("No Tuples Found\n");
    } else {
        while (lookupTuple3Two != NULL) {
            printf("(%s, %s)\n", lookupTuple3Two->Race, lookupTuple3Two->Qualifier);
            lookupTuple3Two = lookupTuple3Two->Next;  // Move to the next node
        }
    }
//    (d) delete (⟨“UTri”, “2023-11-02”⟩, Race-Date)
    printf("Calling delete for ⟨“UTri”, “2023-11-02”⟩ on Race-Date Table\n");
    deleteRD("UTri", "2023-11-02", RD1);
    printRD(RD1);

    printf("Calling delete for ⟨“GVPClassic”,“McDavid’s”⟩ on Race-Sponsor Table\n");
    deleteRS("GVP Classic", "McDavid’s", RS1);
    printRS(RS1);

    printf("Calling delete for ⟨∗,“LizardAde”⟩ on Race-Sponsor Table\n");
    deleteRS(NULL, "LizardAde", RS1);
    printRS(RS1);

    printf("Calling insert for ⟨“GVP Classic”,“Newbie Classic”⟩ on Race-Qualifier Table\n");
    insertRQ("GVP Classic", "Newbie Classic", RQ1);
    printRQ(RQ1);

    printf("Calling insert for ⟨“GVP Classic”,“CSC Marathon”⟩ on Race-Qualifier Table\n");
    insertRQ("GVP Classic", "CSC Marathon", RQ1);
    printRQ(RQ1);
    //part one ends

    //part 2 starts

    /*

        //PNCZHASHTABLE table = {NULL};

        PNCZHASHTABLE table2 = {NULL};

        // insert on rpt
        insertRPT("UTri", 69441, "01:45:12", table2);
        insertRPT("CSC Marathon", 31444, "01:22:22", table2);

        queryTime(table, table2, "John Doe", "Buffalo Stampede");
        queryTime(table, table2, "E.Allen", "CSC Marathon"); */
    printf("Starting the REPL loop to answer what time did Name get in Race?:\n");
    REPL_Name_Race();
    printf("Starting the REPL loop to answer what date(s) did Name run a race sponsored by Sponsor?:\n");
    REPL_Date_Name_Sponsor();


    //what time did name get on race?



    //part 2 ends

    //part 3 starts
    RPTHASHTABLE RPT2 = {NULL};
    new_RPT(RPT2);
    printf("Performing Selection on RPT where Race = GVP Classic. \n");
    //printRPT(RPT2);
    RPTHASHTABLE* SelectionRPT= select_RPT_Race(RPT2, "GVP Classic");
    //RPT_TUPLELIST temp = SelectionRPT;
    //printf("RPT Table After Selection: \n");
    for (int i = 0; i < 1009; i++) {
        RPT_TUPLELIST temp = (*SelectionRPT)[i];
        while (temp != NULL) {
            printf("Race: %s, PId: %d, Time: %s\n", temp->Race, temp->PId, temp->Time);
            temp = temp->Next;
        }
    }

    printf("Performing Projection on PId for RPT relation created from Selection where Race = GVP Classic.\n");

//the version that works
    RPT_Projection_TUPLELIST ProjectionRPT = project_RPT_PId(SelectionRPT);

    RPT_Projection_TUPLELIST temp = ProjectionRPT;
    while (temp != NULL) {
        printf("PId: %d\n", temp->PId);
        temp = temp->Next;
    }

    //
    /*
    printf("2nd ver of projection doesnt work\n");
    RPT_Projection_HASHTABLE* ProjectionRPT2= project_RPT_PId(SelectionRPT);
    //RPT_TUPLELIST temp = SelectionRPT;
    for (int i = 0; i < 1009; i++) {
        RPT_Projection_TUPLELIST temp = (*ProjectionRPT2)[i];
        //printf("Checking index %d...\n", i);
        while (temp != NULL) {
            printf("PId: %d\n", temp->PId);
            temp = temp->Next;
        }
    }
    */

    printf("Performing Natural Join on RD and RS relations where Race is the common column.\n");


    RDHASHTABLE RD2 = {NULL};
    new_RD(RD2);
    RSHASHTABLE RS2 = {NULL};
    new_RS(RS2);

    RDRS_Join_HASHTABLE* joinRDRS = join_RD_RS(&RD2, &RS2);
    for (int i = 0; i < 1009; i++) {
        RDRS_Join_TUPLELIST current = (*joinRDRS)[i];
        while (current != NULL) {
            // Print the joined tuple
            printf("Race: %s, Date: %s, Sponsor: %s\n", current->Race, current->Date, current->Sponsor);
            current = current->Next;  // Move to the next tuple in the linked list
        }
    }
    printf("Selecting tuples where Date=2023-10-02 for joined RD and RS relation, then projecting on Sponsor column.\n");

    //RDRS_Join_HASHTABLE* joinRDRS = join_RD_RS(RD2, RS2);
    /*
    for (int i = 0; i < 1009; i++) {
        RDRS_Join_TUPLELIST current = (*joinRDRS)[i];
        while (current != NULL) {
            // Print the joined tuple
            printf("Race: %s, Date: %s, Sponsor: %s\n", current->Race, current->Date, current->Sponsor);
            current = current->Next;  // Move to the next tuple in the linked list
        }
    }
    */

    RDRS_Join_HASHTABLE* SelectionRDRS= select_RDRS_Date(*joinRDRS, "2023-10-02");
    //RPT_TUPLELIST temp = SelectionRPT;
    //printf("RD and RS Relation After Selection: \n");
    for (int i = 0; i < 1009; i++) {
        RDRS_Join_TUPLELIST temp = (*SelectionRDRS)[i];
        while (temp != NULL) {
            printf("Race: %s, Date: %s, Sponsor: %s\n", temp->Race, temp->Date, temp->Sponsor);
            temp = temp->Next;
        }
    }
    //printf("Relation after Projection on Sponsor: \n");

    RDRS_Multi_TUPLELIST ProjectionRDRS = project_RDRS_Sponsor(SelectionRDRS);

    RDRS_Multi_TUPLELIST temp2 = ProjectionRDRS;
    if (temp2== NULL) {
        printf("No tuple found.\n");
    }
    while (temp2 != NULL) {
        printf("Sponsor: %s\n", temp2->Sponsor);
        temp2 = temp2->Next;
    }




}

    //part 3 ends