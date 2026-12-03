/**
 * @file EUSCI_B1_I2C.c
 * @brief Source code for the EUSCI_B1_I2C driver.
 *
 * This file contains the function definitions for the EUSCI_B1_I2C driver.
 * The EUSCI_B1_I2C driver uses busy-wait implementation.
 *
 * @note This function assumes that the necessary pin configurations for I2C communication have been performed
 *       on the corresponding pins. The output from the pins will be observed using an oscilloscope.
 *       - P6.4 (SDA)
 *       - P6.5 (SCL)
 *
 * For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include "../inc/EUSCI_B1_I2C.h"

void EUSCI_B1_I2C_Init()
{
    // Hold the EUSCI_B1 module in reset mode by setting the
    // UCSWRST bit (Bit 0) in the UCBxCTLW0 register
    EUSCI_B1->CTLW0 |= 0x0001;

    // Configure the master and slave device addresses to be 7 bits by clearing the
    // UCA10 and UCSLA10 bits (Bits 15 and 14)
    EUSCI_B1->CTLW0 &= ~0xC000;

    EUSCI_B1->CTLW0 &= ~0x2000;

    EUSCI_B1->CTLW0 |= 0x0800;

    EUSCI_B1->CTLW0 |= 0x0600;

    EUSCI_B1->CTLW0 |= 0x0100;

    EUSCI_B1->CTLW0 |= 0x00C0;

    EUSCI_B1->CTLW0 &= ~0x0020;

    EUSCI_B1->CTLW0 &= ~0x0010;

    EUSCI_B1->CTLW0 &= ~0x0008;

    EUSCI_B1->CTLW0 &= ~0x0004;

    EUSCI_B1->CTLW0 &= ~0x0002;

    EUSCI_B1->CTLW1 &= ~0x01FF;

    // Setting the I2C clock prescaler value to 30
    EUSCI_B1->BRW = 30;

    // Configuring the SDA and SCL
    P6->SEL0 |= 0x30;
    P6->SEL1 &= ~0x30;

    // Ensure that all of the I2C interrupts are disabled by clearing
    // Bits 14 to 0 in the UCBxIE register
    EUSCI_B1->IE &= ~0x7FFF;

    // Take the EUSCI_B1 Module out of reset mode by clearing the
    // UCSWRST bit (Bit 0) in the UCBxCTLW0 register
    EUSCI_B1->CTLW0 &= ~0x0001;
}

void EUSCI_B1_I2C_Send_A_Byte(uint8_t slave_address, uint8_t data)
{
    while((EUSCI_B1->STATW & 0x0010) != 0);
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;
    while ((EUSCI_B1->IFG & 0x0002) == 0);
    EUSCI_B1->TXBUF = data;
    while ((EUSCI_B1->IFG & 0x0002) == 0);
    EUSCI_B1->CTLW0 |= 0x0004; // Generate STOP after the data byte.
    EUSCI_B1->IFG &= ~0x0002;
}

void EUSCI_B1_I2C_Send_Multiple_Bytes(uint8_t slave_address, uint8_t *data_buffer, uint32_t packet_length)
{
    while((EUSCI_B1->STATW & 0x0010) != 0);
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0004) | 0x0012;
    for (int i = 0; i < packet_length; i++){
        while ((EUSCI_B1->IFG & 0x0002) ==0);
        EUSCI_B1->TXBUF = data_buffer[i];
    }

    while((EUSCI_B1->IFG & 0x0002) == 0);
    EUSCI_B1->CTLW0 |= 0x0004;
    EUSCI_B1->IFG &= ~0x0002;
}

uint8_t EUSCI_B1_I2C_Receive_A_Byte(uint8_t slave_address)
{
    // Procedure step 8: one-byte master receive with START and STOP.
    while ((EUSCI_B1->STATW & 0x0010) != 0);
    EUSCI_B1->CTLW0 |= 0x0001;
    EUSCI_B1->TBCNT = 1;
    EUSCI_B1->CTLW0 &= ~0x0001;
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0006;
    while ((EUSCI_B1->IFG & 0x0001) == 0);
    return (uint8_t)EUSCI_B1->RXBUF;
}

void EUSCI_B1_I2C_Receive_Multiple_Bytes(uint8_t slave_address, uint8_t *data_buffer, uint16_t packet_length)
{
    // Procedure step 9: receive bytes, requesting STOP before the last byte.
    EUSCI_B1->I2CSA = slave_address;
    EUSCI_B1->CTLW0 = (EUSCI_B1->CTLW0 & ~0x0010) | 0x0002;
    for (uint16_t i = 0; i < packet_length; i++)
    {
        if (i == packet_length - 1)
        {
            EUSCI_B1->CTLW0 |= 0x0004;
        }
        while ((EUSCI_B1->IFG & 0x0001) == 0);
        data_buffer[i] = (uint8_t)EUSCI_B1->RXBUF;
    }
    while ((EUSCI_B1->CTLW0 & 0x0004) != 0);
}
