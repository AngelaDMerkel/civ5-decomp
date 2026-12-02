#include "FTCPNetStream.h"

int FTCPNetStream::Peek(char* buffer, int len)
{
    unsigned int timeout = m_uTimeoutMs;
    if (timeout != 0)
    {
        timeval tv;
        timeval* ptv = &tv;
        if (timeout == (unsigned int)-1)
            ptv = 0;
        else
        {
            unsigned int sec = timeout / 1000;
            tv.tv_usec = (timeout - sec * 1000) * 1000;
            tv.tv_sec = sec;
        }
        fd_set set;
        set.fd_array[0] = m_socket;
        set.fd_count = 1;
        if (select((int)m_socket + 1, &set, 0, 0, ptv) < 1)
            return 0;
        if (!FD_ISSET(m_socket, &set))
            return 0;
    }
    int n = recv(m_socket, buffer, len, MSG_PEEK);
    if (n > 0)
        return n;
    if (n < 0 && WSAGetLastError() != WSAEWOULDBLOCK)
        return -1;
    return 0;
}
