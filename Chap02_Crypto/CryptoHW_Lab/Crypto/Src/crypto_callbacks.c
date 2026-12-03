/*
 * crypto_callbacks.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "main.h"
#include "crypto_callback.h"

extern HASH_HandleTypeDef hhash;
extern PKA_HandleTypeDef hpka;



volatile uint8_t hal_hash_EndOfProcess = 0;
volatile uint8_t hal_pka_ErrorCallback = 0;
volatile uint8_t hal_pka_EndOfProcess = 0;


void HAL_HASH_ErrorCallback(HASH_HandleTypeDef *hhash){
	printf("hash operation error \n\r");
}
void HAL_HASH_DgstCpltCallback(HASH_HandleTypeDef *hhash){
	hal_hash_EndOfProcess = 1;
	printf("hash operation complete \n\r");

}




void HAL_PKA_ErrorCallback(PKA_HandleTypeDef *hpka) {
	hal_pka_ErrorCallback = 1;
	printf("pka operation error \n\r");

}
void HAL_PKA_OperationCpltCallback(PKA_HandleTypeDef *hpka) {
	hal_pka_EndOfProcess = 1;
	printf("pka operation completed \n\r");
}
