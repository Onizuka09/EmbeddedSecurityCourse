/*
 * test_rng.c
 *
 *  Created on: Dec 2, 2026
 *      Author: moktar
 */
#include "main.h"
#include "rng_test.h"
#include "cmox_crypto.h"
const uint8_t Entropy[] =
{
  0x4c, 0xfb, 0x21, 0x86, 0x73, 0x34, 0x6d, 0x9d, 0x50, 0xc9, 0x22, 0xe4, 0x9b, 0x0d, 0xfc, 0xd0,
  0x90, 0xad, 0xf0, 0x4f, 0x5c, 0x3b, 0xa4, 0x73, 0x27, 0xdf, 0xcd, 0x6f, 0xa6, 0x3a, 0x78, 0x5c
};
const uint8_t Nonce[] =
{
  0x01, 0x69, 0x62, 0xa7, 0xfd, 0x27, 0x87, 0xa2, 0x4b, 0xf6, 0xbe, 0x47, 0xef, 0x37, 0x83, 0xf1
};

uint8_t random_32_bytes[32];

 void test_rng(){

	 cmox_drbg_handle_t* drgb_ctx;
	 cmox_ctr_drbg_handle_t Drbg_Ctx;
	 cmox_drbg_retval_t retval;
	 drgb_ctx = cmox_ctr_drbg_construct(&Drbg_Ctx, CMOX_CTR_DRBG_AES256_FAST);
	  if (drgb_ctx == NULL)
	  {
	    Error_Handler();
	  }

	  retval = cmox_drbg_init(drgb_ctx,
			  Entropy, sizeof(Entropy),
	                          NULL, 0,
	                          Nonce, sizeof(Nonce));
	   if (retval != CMOX_DRBG_SUCCESS)
	   {
	     Error_Handler();
	   }
	   retval = cmox_drbg_generate(drgb_ctx,
	                      NULL, 0,
						  random_32_bytes,
	                      sizeof(random_32_bytes));
	   if (retval != CMOX_DRBG_SUCCESS)
		   {
		     Error_Handler();
		   }
		printf("Random number:  \n\r");
		for (int i = 0; i < 32; i++) {
			printf("%02X", random_32_bytes[i]);
		}
		printf("\n\r");
		cmox_drbg_cleanup(drgb_ctx);

 }


