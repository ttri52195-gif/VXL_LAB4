/*
 * Scheduler.c
 *
 *  Created on: Nov 13, 2025
 *      Author: admin
 */
#include "Scheduler.h"

sTask* head = NULL;
unsigned char size = 0;
unsigned char Error_code_G;
uint32_t     delta_time = 0;

void SCH_Init(void){
    sTask* temp;
    while(head){
        temp = head;
        head = head->next;
        free(temp);
    }
    head = NULL;
    size = 0;
    Error_code_G = ERROR_SCH_NORMAL;
}

unsigned char SCH_Add_Task(void (*pFunction)(), unsigned int DELAY, unsigned int PERIOD){

	delta_time = 0;

    if(size >= SCH_MAX_TASKS){
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return SCH_MAX_TASKS;
    }

    sTask* insert = (sTask*) malloc(sizeof(sTask));

    if(insert == NULL){
        return SCH_MAX_TASKS;
    }

    insert->pTask = pFunction;
    insert->Delay = DELAY;
    insert->Period = PERIOD;
    insert->RunMe = 0;
    insert->TaskID = size;
    insert->next = NULL;

    if(head == NULL){
        head = insert;
        size++;
        return insert->TaskID;
    }

    if(DELAY < head->Delay){
        insert->next = head;
        head->Delay -= DELAY;
        head = insert;
        size++;
        return insert->TaskID;
    }

    sTask* p = head;
    sTask*prev = NULL;
    while(p){

        delta_time += p->Delay;
        if(delta_time > DELAY){

            insert->Delay = DELAY - (delta_time-p->Delay);
            insert->next = p;
            prev->next   = insert;
            p->Delay     =  p->Delay - insert->Delay;
            size++;

            return insert->TaskID;
        }
        prev = p;
        p = p->next;
    }

    insert->Delay = DELAY-delta_time;
    prev->next = insert;
    size++;

    return insert->TaskID;
}

unsigned char SCH_Delete_Task(const char TASK_INDEX){

    if(TASK_INDEX >= size || size == 0 || head == NULL){
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return Error_code_G;
    }

    sTask* p = head;
    size--;

    if(TASK_INDEX == 0){
        head = head->next;
        free(p);
        p = NULL;
        return ERROR_SCH_NORMAL;
    }

    sTask* delete_node = p->next;
    p->next = delete_node->next;

    if(p->next->next != NULL){
        p->next->next->Delay = delete_node->Delay;
    }
    free(delete_node);
    delete_node = NULL;
    return ERROR_SCH_NORMAL;
}

void SCH_Dispatch_Tasks(void){

    if(head == NULL) return;
    if(head->Period == 0){
      SCH_Delete_Task(0);
     }
    if(head->RunMe > 0){

        (*head->pTask)();
        head->RunMe--;

        uint32_t delay = head->Period;
        void ( * pTask) ( void )  = head->pTask;

        SCH_Delete_Task(0);

        SCH_Add_Task(pTask, delay, delay);
    }

    SCH_Report_Status();
    SCH_Go_To_Sleep();
}

void SCH_Update(void){
    if(head == NULL) return;

    if(head->Delay > 0){
        head->Delay--;
    }

    else{

        head->RunMe++;
    }
}

void SCH_Go_To_Sleep(void){
    // Low power mode implementation
}

void SCH_Report_Status(void){
    // Error reporting implementation
}
