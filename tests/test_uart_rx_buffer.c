#include <assert.h>

#include "uart_rx_buffer.h"

static void test_fifo_order(void)
{
    unsigned char data;

    UART_RxBuffer_Reset();
    UART_RxBuffer_Push(0x12);
    UART_RxBuffer_Push(0x34);

    assert(UART_RxBuffer_Count() == 2U);
    assert(UART_RxBuffer_Read(&data) == 1U);
    assert(data == 0x12U);
    assert(UART_RxBuffer_Read(&data) == 1U);
    assert(data == 0x34U);
    assert(UART_RxBuffer_Read(&data) == 0U);
}

static void test_256_bytes_and_wrap(void)
{
    unsigned int index;
    unsigned char data;

    UART_RxBuffer_Reset();
    for (index = 0U; index < 256U; ++index)
    {
        UART_RxBuffer_Push((unsigned char)index);
    }

    assert(UART_RxBuffer_Count() == 256U);
    for (index = 0U; index < 256U; ++index)
    {
        assert(UART_RxBuffer_Read(&data) == 1U);
        assert(data == (unsigned char)index);
    }
    assert(UART_RxBuffer_Count() == 0U);
}

static void test_discard_new_byte_when_full(void)
{
    unsigned int index;
    unsigned char data;

    UART_RxBuffer_Reset();
    for (index = 0U; index < 256U; ++index)
    {
        UART_RxBuffer_Push((unsigned char)index);
    }
    UART_RxBuffer_Push(0xAA);

    assert(UART_RxBuffer_Count() == 256U);
    assert(UART_RxBuffer_Overflowed() == 1U);
    assert(UART_RxBuffer_Read(&data) == 1U);
    assert(data == 0x00U);
}

int main(void)
{
    test_fifo_order();
    test_256_bytes_and_wrap();
    test_discard_new_byte_when_full();
    return 0;
}
