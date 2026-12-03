/*
 * ecc_test.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "main.h"
#include "ecc_test.h"
#include "cmox_crypto.h"
#include "rng_test.h"
extern uint8_t random_32_bytes[32];

#define EC_LEN 32
#define KEY_LEN 64
#define SIG_LEN 64
__ALIGN_BEGIN uint8_t signature[SIG_LEN] __ALIGN_END;

#define MSG_LEN 12
uint8_t msg_to_send[] = "Hello World!";
uint8_t msghash[32];

__ALIGN_BEGIN uint8_t PrivateKey[EC_LEN] __ALIGN_END;
__ALIGN_BEGIN uint8_t PublicKey[KEY_LEN] __ALIGN_END;
__ALIGN_BEGIN static uint8_t Nonce[EC_LEN] __ALIGN_END;
uint8_t Working_Buffer[2000];
cmox_ecc_handle_t EccCtx;

void ECC_DSA_test() {
	size_t msghash_len = 0;
	cmox_ecc_retval_t eccretval;
	size_t Nonce_len = 0;
	size_t signature_len = 0;
	uint32_t signatrue_verif_result = 0;
	size_t privateKey_len = 0;
	size_t publicKey_len = 0;
	// 1- calculate SHA-256
	printf("===== PKA: ECC DSA =====\n\r");
	cmox_hash_retval_t hretval = cmox_hash_compute(CMOX_SHA256_ALGO,
			msg_to_send, MSG_LEN, msghash,
			CMOX_SHA256_SIZE, &msghash_len);
	if (hretval != CMOX_HASH_SUCCESS) {
		Error_Handler();
	}
	printf("Message HASH \n\r");
	for (int i = 0; i < EC_LEN; i++) {
		printf("%02X", msghash[i]);
	}
	printf("\n\r");
// 2- perapare ecc context
	cmox_ecc_construct(&EccCtx, CMOX_MATH_FUNCS_SUPERFAST256, Working_Buffer,
			sizeof(Working_Buffer));
// 2- generate keys

	test_rng();
	eccretval = cmox_ecdsa_keyGen(&EccCtx, CMOX_ECC_SECP256R1_HIGHMEM,
			random_32_bytes, sizeof(random_32_bytes), PrivateKey,
			&privateKey_len, PublicKey, &publicKey_len);
	printf("Private key :  \n\r");
	for (int i = 0; i < privateKey_len; i++) {
		printf("%02X", PrivateKey[i]);
	}
	printf("\n\r");
	printf("Public key :  \n\r");
	for (int i = 0; i < publicKey_len; i++) {
		printf("%02X", PublicKey[i]);
	}
	printf("\n\r");

// 3- Generate Nonce
	eccretval = cmox_ecdsa_getDetNonce(&EccCtx, CMOX_ECC_SECP256R1_HIGHMEM,
			CMOX_HMAC_SHA256, /* for the HMAC, use the same algo used to hash the message */
			PrivateKey, privateKey_len, /* Private key for signature */
			msghash, CMOX_SHA256_SIZE, /* Digest to sign */
			Nonce, &Nonce_len);

// 4- Generate Signature
	eccretval = cmox_ecdsa_sign(&EccCtx, /* ECC context */
	CMOX_ECC_SECP256R1_HIGHMEM, /* ECC curve selected */
	Nonce, Nonce_len, /* Deterministic nonce seed buffer */
	PrivateKey, privateKey_len, /* Private key for signature */
	msghash, CMOX_SHA256_SIZE, /* Digest to sign */
	signature, &signature_len); /* Data buffer to receive signature */
	printf("Signature :  \n\r");
	for (int i = 0; i < signature_len; i++) {
		printf("%02X", signature[i]);
	}
	printf("\n\r");
// 5- Verify signature

	eccretval = cmox_ecdsa_verify(&EccCtx, /* ECC context */
	CMOX_ECC_SECP256R1_HIGHMEM, /* ECC curve selected */
	PublicKey, publicKey_len, /* Public key for verification */
	msghash, CMOX_SHA256_SIZE, /* Digest to verify */
	signature, signature_len, /* Data buffer of the signature */
	&signatrue_verif_result); /* Fault check variable: */
	printf(" retval=0x%lX result=0x%lX\n\r", (unsigned long) eccretval,
							(unsigned long) signatrue_verif_result);
	if (eccretval == CMOX_ECC_AUTH_SUCCESS) {
		printf("Signature  is valid \n\r");
	} else {
		printf("Signature error \n\r");
	}

	printf("testing tampered signature \n\r");
	msghash[0] ^= 1;
	signatrue_verif_result = 0;
	eccretval = cmox_ecdsa_verify(&EccCtx, /* ECC context */
				CMOX_ECC_SECP256R1_HIGHMEM, /* ECC curve selected */
				PublicKey, publicKey_len, /* Public key for verification */
				msghash, CMOX_SHA256_SIZE, /* Digest to verify */
				signature, signature_len, /* Data buffer of the signature */
				&signatrue_verif_result); /* Fault check variable: */
	printf(" retval=0x%lX result=0x%lX\n\r", (unsigned long) eccretval,
							(unsigned long) signatrue_verif_result);
	if (eccretval == CMOX_ECC_AUTH_SUCCESS) {
		printf("Signature  is valid \n\r");

	} else {
		printf("Signature error \n\r");
	}

}
