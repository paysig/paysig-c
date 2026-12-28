#include "paysig.h"
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
 curl_global_init(CURL_GLOBAL_DEFAULT); // Initialize once before starting threads.
 char *response=NULL; long status=0;
 int result=paysig_request(getenv("PAYSIG_API_KEY"),getenv("PAYSIG_API_SECRET"),"POST","/api/v2/checkouts","{\"amount_usd\":\"25.00\",\"order_reference\":\"ORDER-1001\"}","checkout-ORDER-1001",&response,&status);
 if(result){fprintf(stderr,"PaySig request failed (HTTP %ld)\n",status);return 1;}
 puts(response); // Parse JSON and persist id + checkout_url in your order database.
 paysig_free(response);curl_global_cleanup();return 0;
}
