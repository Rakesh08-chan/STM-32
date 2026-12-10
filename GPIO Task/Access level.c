
#include <stdint.h>

/* Register observation variables */
volatile uint32_t privileged_control;
volatile uint32_t privileged_ipsr;
volatile uint32_t privileged_xpsr;

volatile uint32_t unprivileged_control;
volatile uint32_t unprivileged_ipsr;
volatile uint32_t unprivileged_xpsr;


/* Read CONTROL register */
static inline uint32_t read_CONTROL(void)
{
    uint32_t value;

    __asm volatile (
        "MRS %0, CONTROL"
        : "=r"(value)
    );

    return value;
}


/* Read IPSR register */
static inline uint32_t read_IPSR(void)
{
    uint32_t value;

    __asm volatile (
        "MRS %0, IPSR"
        : "=r"(value)
    );

    return value;
}


/* Read xPSR register */
static inline uint32_t read_xPSR(void)
{
    uint32_t value;

    __asm volatile (
        "MRS %0, xPSR"
        : "=r"(value)
    );

    return value;
}


int main(void)
{
    /* Stage 1: Privileged Thread Mode */

    privileged_control = read_CONTROL();
    privileged_ipsr = read_IPSR();
    privileged_xpsr = read_xPSR();


    /* Stage 2: Change to Unprivileged Thread Mode */

    uint32_t value = 1;

    __asm volatile (
        "MSR CONTROL, %0  \n"
        "ISB"
        :
        : "r"(value)
        : "memory"
    );


    /* Stage 3: Read Unprivileged Thread Mode */

    unprivileged_control = read_CONTROL();
    unprivileged_ipsr = read_IPSR();
    unprivileged_xpsr = read_xPSR();


    /* Stage 4: Infinite loop */

    while (1)
    {

    }
}

