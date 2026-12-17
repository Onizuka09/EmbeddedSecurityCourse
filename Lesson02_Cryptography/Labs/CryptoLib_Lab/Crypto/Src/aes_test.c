/*
 * aes_test.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "aes_test.h"
#include "main.h"
#include <cmox_crypto.h>

#define INPUT_DATA_SIZE 16

__ALIGN_BEGIN static const uint8_t pKeyAES[INPUT_DATA_SIZE] __ALIGN_END = {
		0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6, 0xab, 0xf7, 0x15, 0x88,
		0x09, 0xcf, 0x4f, 0x3c };

__ALIGN_BEGIN uint8_t input_data[INPUT_DATA_SIZE] __ALIGN_END = { 0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40,
		0x9f, 0x96, 0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a, };

__ALIGN_BEGIN uint8_t nist_expected_output[INPUT_DATA_SIZE] __ALIGN_END = { 0x3a, 0xd7, 0x7b, 0xb4, 0x0d,
		0x7a, 0x36, 0x60, 0xa8, 0x9e, 0xca, 0xf3, 0x24, 0x66, 0xef, 0x97 };

__ALIGN_BEGIN uint8_t encrypted_data[INPUT_DATA_SIZE] __ALIGN_BEGIN;
uint8_t decrypted_data[INPUT_DATA_SIZE];

__ALIGN_BEGIN static const uint8_t pKeyAES2[INPUT_DATA_SIZE] __ALIGN_END =
{	0xde ,0xad ,0xbe ,0xef, 0xde ,0xad ,0xbe, 0xef , 0xde ,0xad ,0xbe, 0xef , 0xde ,0xad ,0xbe ,0xef};

#define SECRET_MESSAGE "Hello World!"
#define SECRET_MESSAGE_LEN 12
uint8_t input_data2[INPUT_DATA_SIZE];
uint8_t encrypted_data2[INPUT_DATA_SIZE];
uint8_t decrypted_data2[INPUT_DATA_SIZE];
void Test_AES_ECB() {
	size_t encrypted_data_size = 0 ;
	size_t decryption_data_size = 0 ;

	printf("============= Test 1 AES ECB 128 bit key ================== \n\r");
	cmox_cipher_retval_t status = 0;
	status = cmox_cipher_encrypt(CMOX_AESFAST_ECB_ENC_ALGO, input_data,
			sizeof(input_data), pKeyAES, sizeof(pKeyAES), NULL, 0, encrypted_data,
			&encrypted_data_size);
	if (status != CMOX_CIPHER_SUCCESS) {
		Error_Handler();
	}

	printf("Encrypted data: \n\r");
	for (int i = 0; i < INPUT_DATA_SIZE; i++) {
		printf("0x%X\t", encrypted_data[i]);
	}
	printf("\n\r");
	printf("comparing NIST test vector with AES-ECB cyphertext \n\r");
	if (memcmp(nist_expected_output, encrypted_data,
			sizeof(nist_expected_output)) == 0) {
		printf("encryption succeeded \n\r");
	} else {
		printf("encryption failed \n\r");
	}

	status = cmox_cipher_decrypt(CMOX_AESFAST_ECB_DEC_ALGO,
			encrypted_data, encrypted_data_size,
	pKeyAES, sizeof(pKeyAES),
	NULL, 0,
	decrypted_data, &decryption_data_size);
	/* Verify API returned value */
	if (status != CMOX_CIPHER_SUCCESS) {
		Error_Handler();
	}

	printf("Decrypted data: \n\r");
	for (int i = 0; i < INPUT_DATA_SIZE; i++) {
		printf("0x%X\t", decrypted_data[i]);
	}
	printf("\n\r");
	printf("============= Test 2 AES ECB 128 bit key ================== \n\r");
	memset(input_data2, (INPUT_DATA_SIZE - SECRET_MESSAGE_LEN),	INPUT_DATA_SIZE);
	memcpy(input_data2, SECRET_MESSAGE, SECRET_MESSAGE_LEN);
	status = cmox_cipher_encrypt(CMOX_AESFAST_ECB_ENC_ALGO, input_data2,
				sizeof(input_data2), pKeyAES2, sizeof(pKeyAES2), NULL, 0, encrypted_data2,
				&encrypted_data_size);
	if (status != CMOX_CIPHER_SUCCESS) {
			Error_Handler();
		}

	printf("Encrypted data: \n\r");
	//	5f9901a07619c4f782ddfb6db028f9ed

	printf("0x");
	for (int i = 0; i < 16; i++) {
		printf("%02X", encrypted_data2[i]);
	}
	printf("\n\r");
	status = cmox_cipher_decrypt(CMOX_AESFAST_ECB_DEC_ALGO,
			encrypted_data2, encrypted_data_size,
	pKeyAES2, sizeof(pKeyAES2),
	NULL, 0,
	decrypted_data2, &decryption_data_size);
	/* Verify API returned value */
	if (status != CMOX_CIPHER_SUCCESS) {
		Error_Handler();
	}

	printf("Decrypted data: \n\r");
	printf("0x");
	for (int i = 0; i < SECRET_MESSAGE_LEN; i++) {
		printf("%02X", decrypted_data2[i]);
	}
	printf("\n\r");
	for (int i = 0; i < SECRET_MESSAGE_LEN; i++) {
		printf("%c", decrypted_data2[i]);
	}
	printf("\n\r");

}
