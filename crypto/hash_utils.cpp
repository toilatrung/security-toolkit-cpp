#include "hash_utils.h"
#include <windows.h>
#include <wincrypt.h>
#include <sstream>
#include <iomanip>

using namespace std;

string compute_hash_wincrypt(const string& msg, ALG_ID alg) {
    static HCRYPTPROV hProv = 0;
    static bool initialized = false;
    
    if (!initialized) {
        if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
            return "";
        }
        initialized = true;
    }

    HCRYPTHASH hHash = 0;
    string result = "";

    if (CryptCreateHash(hProv, alg, 0, 0, &hHash)) {
        if (CryptHashData(hHash, (const BYTE*)msg.data(), msg.length(), 0)) {
            DWORD hashLen = 0;
            DWORD len = sizeof(DWORD);
            CryptGetHashParam(hHash, HP_HASHSIZE, (BYTE*)&hashLen, &len, 0);

            if (hashLen > 0) {
                BYTE* hashVal = new BYTE[hashLen];
                if (CryptGetHashParam(hHash, HP_HASHVAL, hashVal, &hashLen, 0)) {
                    stringstream ss;
                    for (DWORD i = 0; i < hashLen; i++) {
                        ss << hex << setw(2) << setfill('0') << (int)hashVal[i];
                    }
                    result = ss.str();
                }
                delete[] hashVal;
            }
        }
        CryptDestroyHash(hHash);
    }
    return result;
}

string compute_hash(const string& msg, const string& algo) {
    if (algo == "md5") return compute_hash_wincrypt(msg, CALG_MD5);
    if (algo == "sha1") return compute_hash_wincrypt(msg, CALG_SHA1);
    if (algo == "sha256") return compute_hash_wincrypt(msg, CALG_SHA_256);
    return "";
}
