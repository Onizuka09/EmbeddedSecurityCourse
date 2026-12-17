/*
 * ecc_test.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "main.h"
#include "ecc_test.h"

extern HASH_HandleTypeDef hhash;
extern PKA_HandleTypeDef hpka;
extern RNG_HandleTypeDef hrng;

extern uint8_t hal_hash_EndOfProcess;
extern uint8_t hal_pka_ErrorCallback;
extern uint8_t hal_pka_EndOfProcess;

#define EC_LEN 32
#define EC_COEF_SIGN 1  /* 1 = a is negative */

static const uint8_t P256_p[32] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		0xFF, };

static const uint8_t P256_a_abs[32] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x03, };

static const uint8_t P256_b[32] = { 0x5A, 0xC6, 0x35, 0xD8, 0xAA, 0x3A, 0x93,
		0xE7, 0xB3, 0xEB, 0xBD, 0x55, 0x76, 0x98, 0x86, 0xBC, 0x65, 0x1D, 0x06,
		0xB0, 0xCC, 0x53, 0xB0, 0xF6, 0x3B, 0xCE, 0x3C, 0x3E, 0x27, 0xD2, 0x60,
		0x4B, };

static const uint8_t P256_n[32] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00,
		0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xBC, 0xE6, 0xFA,
		0xAD, 0xA7, 0x17, 0x9E, 0x84, 0xF3, 0xB9, 0xCA, 0xC2, 0xFC, 0x63, 0x25,
		0x51, };

static const uint8_t P256_Gx[32] = { 0x6B, 0x17, 0xD1, 0xF2, 0xE1, 0x2C, 0x42,
		0x47, 0xF8, 0xBC, 0xE6, 0xE5, 0x63, 0xA4, 0x40, 0xF2, 0x77, 0x03, 0x7D,
		0x81, 0x2D, 0xEB, 0x33, 0xA0, 0xF4, 0xA1, 0x39, 0x45, 0xD8, 0x98, 0xC2,
		0x96, };

static const uint8_t P256_Gy[32] = { 0x4F, 0xE3, 0x42, 0xE2, 0xFE, 0x1A, 0x7F,
		0x9B, 0x8E, 0xE7, 0xEB, 0x4A, 0x7C, 0x0F, 0x9E, 0x16, 0x2B, 0xCE, 0x33,
		0x57, 0x6B, 0x31, 0x5E, 0xCE, 0xCB, 0xB6, 0x40, 0x68, 0x37, 0xBF, 0x51,
		0xF5, };
__ALIGN_BEGIN uint8_t d[EC_LEN] __ALIGN_END;
__ALIGN_BEGIN uint8_t Qx[EC_LEN] __ALIGN_END;
__ALIGN_BEGIN uint8_t Qy[EC_LEN] __ALIGN_END;
void ECC_PKA_key_gen() {
	// re-initialize the PKA
	HAL_PKA_DeInit(&hpka);
	hpka.Instance = PKA;
	if (HAL_PKA_Init(&hpka) != HAL_OK) {
		Error_Handler();
	}

	printf(
			"============= Test 6 ECC P-256 key generation and digital signatrue ================== \n\r");

	printf("=====> ECC P-256 Key generation \n\r");
	if (HAL_PKA_Init(&hpka) != HAL_OK)
		Error_Handler();
	for (int i = 0; i < 32; i += 4) {
		uint32_t r;
		if (HAL_RNG_GenerateRandomNumber(&hrng, &r) != HAL_OK) {
			printf("HAL RNG Error \n\r");
		}
		d[i + 0] = r >> 24;
		d[i + 1] = r >> 16;
		d[i + 2] = r >> 8;
		d[i + 3] = r;
	}
	printf("private number:  \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", d[i]);
	}
	fflush(0);
	printf("\n\r");
	PKA_ECCMulInTypeDef in = { 0 };
	PKA_ECCMulOutTypeDef out = { 0 };
	in.scalarMulSize = EC_LEN;
	in.modulusSize = EC_LEN;
	in.scalarMul = d;
	in.modulus = P256_p;
	in.coefSign = EC_COEF_SIGN;
	in.coefA = P256_a_abs;
	in.coefB = P256_b;
	in.pointX = P256_Gx;
	in.pointY = P256_Gy;
	in.primeOrder = P256_n;

	out.ptX = Qx;
	out.ptY = Qy;

	HAL_PKA_ECCMul_IT(&hpka, &in);
	while (hal_pka_EndOfProcess == 0) {
	}
	HAL_PKA_ECCMul_GetResult(&hpka, &out);
	hal_pka_EndOfProcess = 0;
	printf("Public number Qx:  \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", Qx[i]);
	}
	fflush(0);
	printf("\n\r");
	printf("Public number Qy:  \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", Qy[i]);
	}
	fflush(0);
	printf("\n\r");

}
#define MSG_LEN 12
uint8_t msg_to_send[] = "Hello World!";
uint8_t msghash[32];
__ALIGN_BEGIN uint8_t R[EC_LEN] __ALIGN_END;
__ALIGN_BEGIN uint8_t S[EC_LEN] __ALIGN_END;
__ALIGN_BEGIN uint8_t k[EC_LEN] __ALIGN_END;

void ECC_DSA_test() {
	// 1- calculate SHA-256
	printf("=====> ECC P-256 digital signatrue \n\r");

	if (HAL_HASHEx_SHA256_Start_IT(&hhash, (uint8_t*) msg_to_send, MSG_LEN,
			msghash) != HAL_OK) {
		printf("hash error \n\r");
	}
	while (hal_hash_EndOfProcess == 0) {
	}
	hal_hash_EndOfProcess = 0;
	printf("Message HASH \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", msghash[i]);
	}
	printf("\n\r");
	// generate 128 bit random number
	for (int i = 0; i < 32; i += 4) {
		uint32_t r;
		if (HAL_RNG_GenerateRandomNumber(&hrng, &r) != HAL_OK) {
			printf("HAL RNG Error \n\r");
		}
		k[i + 0] = r >> 24;
		k[i + 1] = r >> 16;
		k[i + 2] = r >> 8;
		k[i + 3] = r;
	}
	printf("=====> signatrue  generation\n\r");

	PKA_ECDSASignInTypeDef sin = { 0 };
	PKA_ECDSASignOutTypeDef sout = { 0 };
	sin.primeOrderSize = EC_LEN;
	sin.modulusSize = EC_LEN;
	sin.coefSign = 1;
	sin.coef = P256_a_abs;
	sin.coefB = P256_b;
	sin.modulus = P256_p;
	sin.primeOrder = P256_n;
	sin.integer = k;
	sin.basePointX = P256_Gx;
	sin.basePointY = P256_Gy;
	sin.hash = msghash;
	sin.privateKey = d;

	sout.RSign = R;
	sout.SSign = S;
	HAL_PKA_ECDSASign_IT(&hpka, &sin);
	while (hal_pka_EndOfProcess == 0) {
	}
	HAL_PKA_ECDSASign_GetResult(&hpka, &sout, NULL);
	hal_pka_EndOfProcess = 0;

	printf("Signature S:  \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", S[i]);
	}
	printf("\n\r");

	printf("Signature R:  \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", R[i]);
	}
	printf("\n\r");
	printf("=====> signature  Verification \n\r");
	PKA_ECDSAVerifInTypeDef vin = { 0 };
	vin.primeOrderSize = EC_LEN;
	vin.modulus = P256_p;
	vin.modulusSize = EC_LEN;
	vin.coefSign = EC_COEF_SIGN;
	vin.coef = P256_a_abs;
	vin.basePointX = P256_Gx;
	vin.basePointY = P256_Gy;
	vin.pPubKeyCurvePtX = Qx;
	vin.pPubKeyCurvePtY = Qy;
	vin.RSign = R;
	vin.SSign = S;
	vin.hash = msghash;
	vin.primeOrder = P256_n;

	HAL_PKA_ECDSAVerif_IT(&hpka, &vin);
//	HAL_PKA_ECDSAVerif(&hpka, &vin, HAL_MAX_DELAY);
	while (hal_pka_EndOfProcess == 0) {
	}
	hal_pka_EndOfProcess = 0;
	if (HAL_PKA_ECDSAVerif_IsValidSignature(&hpka) == 1) {
		printf("Signature  is valid \n\r");
	} else {
		printf("Signature  is not valid \n\r");
	}

	printf("testing tampered signature \n\r");
	msghash[0] ^= 1;
	HAL_PKA_ECDSAVerif_IT(&hpka, &vin);
	while (hal_pka_EndOfProcess == 0) {
	}
	hal_pka_EndOfProcess = 0;
	if (HAL_PKA_ECDSAVerif_IsValidSignature(&hpka) == 1) {
		printf("Signature  is valid \n\r");
	} else {
		printf("Signature  is not valid \n\r");
	}

}
