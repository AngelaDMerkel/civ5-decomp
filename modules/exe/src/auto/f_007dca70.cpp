// src: LIB [0x0088c0e0]
extern "C" int SSL_shutdown(void* ssl);
// src: LIB [0x0088bf20]
extern "C" void SSL_free(void* ssl);
// src: LIB [0x0088b680]
extern "C" void SSL_CTX_free(void* ctx);
// src: LIB [0x0089c2e0]
extern "C" void ERR_free_strings(void);
// src: LIB [0x0089bdc0]
extern "C" void EVP_cleanup(void);
// src: LIB [0x0089b6b0]
extern "C" void CRYPTO_cleanup_all_ex_data(void);

// src: GUESS (confidence: low) [0x009c3000]
class SslConnection_007dca70
{
public:
    // src: GUESS (confidence: medium) [0x007dca70]
    void ShutdownSsl();

    char m_pad000[0x1ac];
    void* m_ctx; // +0x1ac
    void* m_ssl; // +0x1b0
};

void SslConnection_007dca70::ShutdownSsl()
{
    if (m_ssl)
    {
        SSL_shutdown(m_ssl);
        SSL_free(m_ssl);
        m_ssl = 0;
    }
    if (m_ctx)
    {
        SSL_CTX_free(m_ctx);
        m_ctx = 0;
        ERR_free_strings();
        EVP_cleanup();
        CRYPTO_cleanup_all_ex_data();
    }
}
