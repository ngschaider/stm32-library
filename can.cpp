#include "can.h"
#include "utils.h"
#include <exception>


CAN_RX_MAILBOX::CAN_RX_MAILBOX(CAN_RX_MAILBOX_DATA* data, volatile uint32_t* RFxR) {
	this->data = data;
	this->RFxR = RFxR;
}

bool CAN_RX_MAILBOX::isMessagePending() {
	uint8_t count = READ_BIT(*this->RFxR, 1) << 1 | READ_BIT(*this->RFxR, 0);
	return count > 0;
}

uint32_t CAN_RX_MAILBOX::getIdentifier() {
	if(this->isExtendedIdentifierEnabled()) {
		return this->data->RIxR >> 3;
	} else {
		return this->data->RIxR >> 21;
	}
}

bool CAN_RX_MAILBOX::isExtendedIdentifierEnabled() {
	return READ_BIT(this->data->RIxR, 2);
}

bool CAN_RX_MAILBOX::isRemoteTransmissionRequestEnabled() {
	return READ_BIT(this->data->RIxR, 1);
}

uint8_t CAN_RX_MAILBOX::getDataLength() {
	return READ_BIT(this->data->RDTxR, 3) << 3
			| READ_BIT(this->data->RDTxR, 2) << 2
			| READ_BIT(this->data->RDTxR, 1) << 1
			| READ_BIT(this->data->RDTxR, 0) << 0;
}

uint64_t CAN_RX_MAILBOX::getData() {
	return (uint64_t) this->data->RDHxR << 32
			| this->data->RDLxR;
}

void CAN_RX_MAILBOX::release() {
	if(this->isMessagePending()) throw new std::exception();

	SET_BIT(this->RFxR, 5);
	while(!READ_BIT(*this->RFxR, 5));
}


CAN_TX_MAILBOX::CAN_TX_MAILBOX(CAN_TX_MAILBOX_DATA* data) {
	this->data = data;
}

void CAN_TX_MAILBOX::setIdentifier(uint32_t identifier) {
	if(this->isExtendedIdentifierEnabled()) {
		for(int i = 0; i <= 28; i++) {
			WRITE_BIT(&this->data->TIxR, i+3, READ_BIT(identifier, i));
		}
	} else {
		for(int i = 0; i <= 10; i++) {
			WRITE_BIT(&this->data->TIxR, i+21, READ_BIT(identifier, i));
		}
	}
}

void CAN_TX_MAILBOX::enableExtendedIdentifier() {
	SET_BIT(&this->data->TIxR, 2);
}

void CAN_TX_MAILBOX::disableExtendedIdentifier() {
	CLEAR_BIT(&this->data->TIxR, 2);
}

bool CAN_TX_MAILBOX::isExtendedIdentifierEnabled() {
	return READ_BIT(this->data->TIxR, 2);
}

void CAN_TX_MAILBOX::enableRemoteTransmissionRequest() {
	SET_BIT(&this->data->TIxR, 1);
}

void CAN_TX_MAILBOX::disableRemoteTransmissionRequest() {
	CLEAR_BIT(&this->data->TIxR, 1);
}

bool CAN_TX_MAILBOX::isRemoteTransmissionRequestEnabled() {
	return READ_BIT(this->data->TIxR, 1);
}

void CAN_TX_MAILBOX::setDataLength(uint8_t length) {
	for(int i = 0; i <= 3; i++) {
		WRITE_BIT(&this->data->TDTxR, i, READ_BIT(length, i));
	}
}

void CAN_TX_MAILBOX::setData(uint64_t data) {
	this->data->TDLxR = (data >> 00) & 0x00FF;
	this->data->TDHxR = (data >> 32) & 0x00FF;
}

void CAN_TX_MAILBOX::transmit() {
	SET_BIT(&this->data->TIxR, 0);
	while(READ_BIT(this->data->TIxR, 0));
}


CAN::CAN(int num) {
	if(num == 1) {
		this->data = (CAN_Data*) 0x40006400;
	} else if(num == 2) {
		this->data = (CAN_Data*) 0x40006800;
	} else {
		throw new std::exception();
	}

	this->txMailbox0 = new CAN_TX_MAILBOX(&this->data->txMailbox0);
	this->txMailbox1 = new CAN_TX_MAILBOX(&this->data->txMailbox1);
	this->txMailbox2 = new CAN_TX_MAILBOX(&this->data->txMailbox2);
	this->rxMailbox0 = new CAN_RX_MAILBOX(&this->data->rxMailbox0, &this->data->RF0R);
	this->rxMailbox1 = new CAN_RX_MAILBOX(&this->data->rxMailbox1, &this->data->RF1R);
}

CAN::~CAN()  {
	delete this->txMailbox0;
	delete this->txMailbox1;
	delete this->txMailbox2;
	delete this->rxMailbox0;
	delete this->rxMailbox1;
}

/**
 * Resets the CAN module. CAN module goes into sleep mode afterwards.
 */
void CAN::reset() {
	SET_BIT(&this->data->MCR, 15);
	while(READ_BIT(this->data->MCR, 15));
}

void CAN::enableTimeTriggeredCommunicationMode() {
	SET_BIT(&this->data->MCR, 7);
}

void CAN::disableTimeTriggeredCommunicationMode() {
	CLEAR_BIT(&this->data->MCR, 7);
}

/**
 * Enables automatic retransmission of messages until it is successfully transmitted
 */
void CAN::enableAutomaticRetransmission() {
	CLEAR_BIT(&this->data->MCR, 4);
}

/**
 * Disables automatic retransmission of messages. Messages will only be sent once, regardless
 * if the transmission was successful.
 */
void CAN::disableAutomaticRetransmission() {
	SET_BIT(&this->data->MCR, 4);
}

void CAN::enterSleepMode() {
	SET_BIT(&this->data->MCR, 1);
	while(!this->isSleepModeActive());
}

void CAN::exitSleepMode() {
	CLEAR_BIT(&this->data->MCR, 1);
	while(this->isSleepModeActive());
}

void CAN::enterInitMode() {
	SET_BIT(&this->data->MCR, 0);
	while(!this->isInitModeActive());
}

void CAN::exitInitMode() {
	CLEAR_BIT(&this->data->MCR, 0);
	while(this->isInitModeActive());
}

bool CAN::isInitModeActive() {
	return READ_BIT(this->data->MSR, 16);
}

bool CAN::isSleepModeActive() {
	return READ_BIT(this->data->MSR, 15);
}

void CAN::setupTiming(uint16_t brp, uint8_t ts1, uint8_t ts2) {
	if(!this->isInitModeActive()) throw new std::exception();

	// copy TS1
	WRITE_BIT(&this->data->BTR, 16, READ_BIT(ts1, 0));
	WRITE_BIT(&this->data->BTR, 17, READ_BIT(ts1, 1));
	WRITE_BIT(&this->data->BTR, 18, READ_BIT(ts1, 2));
	WRITE_BIT(&this->data->BTR, 19, READ_BIT(ts1, 3));

	// copy TS2
	WRITE_BIT(&this->data->BTR, 20, READ_BIT(ts2, 0));
	WRITE_BIT(&this->data->BTR, 21, READ_BIT(ts2, 1));
	WRITE_BIT(&this->data->BTR, 22, READ_BIT(ts2, 2));

	// copy BRP
	for(int i = 0; i <= 9; i++) {
		WRITE_BIT(&this->data->BTR, i, READ_BIT(brp, i));
	}
}

bool CAN::isTransmitMailbox0Empty() {
	return READ_BIT(this->data->TSR, 26);
}

bool CAN::isTransmitMailbox1Empty() {
	return READ_BIT(this->data->TSR, 27);
}

bool CAN::isTransmitMailbox2Empty() {
	return READ_BIT(this->data->TSR, 28);
}

bool CAN::hasEmptyTransmitMailbox() {
	return this->isTransmitMailbox0Empty() || this->isTransmitMailbox1Empty() || this->isTransmitMailbox2Empty();
}

CAN_TX_MAILBOX* CAN::getEmptyTransmitMailbox() {
	if(!this->hasEmptyTransmitMailbox()) throw new std::exception();

	uint8_t emptyMailbox = READ_BIT(this->data->TSR, 25) << 1 | READ_BIT(this->data->TSR, 24);

	if(emptyMailbox == 0) {
		return this->txMailbox0;
	} else if(emptyMailbox == 1) {
		return this->txMailbox1;
	} else if(emptyMailbox == 2) {
		return this->txMailbox2;
	} else {
		throw new std::exception();
	}
}

void CAN::transmit(uint32_t identifier, uint64_t data) {
	CAN_TX_MAILBOX* mailbox = this->getEmptyTransmitMailbox();
	mailbox->disableExtendedIdentifier();
	mailbox->disableRemoteTransmissionRequest();
	mailbox->setIdentifier(identifier);
	mailbox->setData(data);
	mailbox->transmit();
}

bool CAN::isMessagePending() {
	return this->rxMailbox0->isMessagePending() || this->rxMailbox1->isMessagePending();
}

CAN_RX_MAILBOX* CAN::getPendingMessageMailbox() {
	if(!this->isMessagePending()) throw new std::exception();

	if(this->rxMailbox0->isMessagePending()) {
		return this->rxMailbox0;
	} else if(this->rxMailbox1->isMessagePending()) {
		return this->rxMailbox1;
	} else {
		throw new std::exception();
	}
}
