#include "Int_SI24R1.h"

uint8_t TX_ADDRESS[TX_ADR_WIDTH] = {0x0A,0x01,0x05,0x0E,0x01};  // 定义一个静态发送地址 => 发送地址与接收地址相同


//SPI读写一个字节 => 写入的字节是传入的参数  读取的字节是返回值
static uint8_t SPI_RW(uint8_t byte)
{
	uint8_t rx_data = 0;
     HAL_SPI_TransmitReceive(&hspi1, &byte, &rx_data, 1, 1000);
	 return rx_data;
}

uint8_t Int_SI24R1_Write_Reg(uint8_t reg, uint8_t value)
{
	uint8_t status;

	CSN_LOW();                 
	status = SPI_RW(reg);				
	SPI_RW(value);
	CSN_HIGH();  
	
	return(status);
}


uint8_t Int_SI24R1_Write_Buf(uint8_t reg, const uint8_t *pBuf, uint8_t size)
{
	uint8_t status,byte_ctr;

  CSN_LOW();                                  			
  status = SPI_RW(reg);                          
  for(byte_ctr=0; byte_ctr<size; byte_ctr++)     
    SPI_RW(*pBuf++);
  CSN_HIGH();                                      	

  return(status);       
}							  					   


uint8_t Int_SI24R1_Read_Reg(uint8_t reg)
{
 	uint8_t value;

	CSN_LOW();    
	SPI_RW(reg);			
	value = SPI_RW(0);
	CSN_HIGH();              

	return(value);
}


uint8_t Int_SI24R1_Read_Buf(uint8_t reg, uint8_t *pBuf, uint8_t size)
{
	uint8_t status,byte_ctr;

  CSN_LOW();                                        
  status = SPI_RW(reg);                           
  for(byte_ctr=0;byte_ctr<size;byte_ctr++)
    pBuf[byte_ctr] = SPI_RW(0);                  
  CSN_HIGH();                                        

  return(status);    
}


void Int_SI24R1_RX_Mode(void)
{
	CE_LOW();
	Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH);	// �����豸����ͨ��0ʹ�úͷ����豸��ͬ�ķ��͵�ַ
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_AA, 0x01);               						// ʹ�ܽ���ͨ��0�Զ�Ӧ��
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_RXADDR, 0x01);           						// ʹ�ܽ���ͨ��0
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_CH, CHANNEL);                 						// ѡ����Ƶͨ��0x40
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RX_PW_P0, TX_PLOAD_WIDTH);  						// ����ͨ��0ѡ��ͷ���ͨ����ͬ��Ч���ݿ���
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_SETUP, 0x06);            						// ���ݴ�����2Mbps�����书��7dBm
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + CONFIG, 0x0f);              						// CRCʹ�ܣ�16λCRCУ�飬�ϵ磬����ģʽ
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + STATUS, 0xff);  												//������е��жϱ�־λ
	CE_HIGH();                                            									// ����CE���������豸
}						


void Int_SI24R1_TX_Mode(void)
{
	CE_LOW();
	Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH);     // д�뷢�͵�ַ
	Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH);  // Ϊ��Ӧ������豸������ͨ��0��ַ�ͷ��͵�ַ��ͬ

	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_AA, 0x01);       											// ʹ�ܽ���ͨ��0�Զ�Ӧ��
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + EN_RXADDR, 0x01);   											// ʹ�ܽ���ͨ��0
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + SETUP_RETR, 0x0a);  											// �Զ��ط���ʱ�ȴ�250us+86us���Զ��ط�10��
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_CH, CHANNEL);         											// ѡ����Ƶͨ��0x40
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + RF_SETUP, 0x06);    											// ���ݴ�����2Mbps�����书��7dBm
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG + CONFIG, 0x0e);      											// CRCʹ�ܣ�16λCRCУ�飬�ϵ�
	CE_HIGH();
}


uint8_t Int_SI24R1_RxPacket(uint8_t *rxbuf)
{
	uint8_t state;
	state = Int_SI24R1_Read_Reg(STATUS);  			                 //��ȡ״̬�Ĵ�����ֵ    	  
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG+STATUS,state);               //���RX_DS�жϱ�־

	if(state & RX_DR)								                           //���յ�����
	{
		Int_SI24R1_Read_Buf(RD_RX_PLOAD,rxbuf,TX_PLOAD_WIDTH);     //��ȡ����
		Int_SI24R1_Write_Reg(FLUSH_RX,0xff);					              //���RX FIFO�Ĵ���
		return 0; 
	}	   
	return 1;                                                   //û�յ��κ�����
}



uint8_t Int_SI24R1_TxPacket(uint8_t *txbuf)
{
	uint8_t state;
	CE_LOW();																										  //CE���ͣ�ʹ��SI24R1����
    Int_SI24R1_Write_Buf(WR_TX_PLOAD, txbuf, TX_PLOAD_WIDTH);	    //д���ݵ�TX FIFO,32���ֽ�
 	CE_HIGH();																										  //CE�øߣ�ʹ�ܷ���	   
																					  //�ȴ��������
	state = Int_SI24R1_Read_Reg(STATUS);  	
	while(((state & TX_DS) == 0) && ((state & MAX_RT) == 0))
	{
		state = Int_SI24R1_Read_Reg(STATUS);  
		vTaskDelay(1);
	}										  	   
	Int_SI24R1_Write_Reg(SI24R1_WRITE_REG+STATUS, state); 								//���TX_DS��MAX_RT�жϱ�־
	if(state&MAX_RT)																			    //�ﵽ����ط�����
	{
		Int_SI24R1_Write_Reg(FLUSH_TX,0xff);										    //���TX FIFO�Ĵ��� 
		return 1; 
	}
	if(state&TX_DS)																			      //�������
	{
		return 0;
	}
	return 1;																						  //����ʧ��
}

uint8_t si24r1_rx_buff[5] = {0};

uint8_t Int_SI24R1_Check(void)
{
	HAL_Delay(200);
	//1.测试SPI通信能够正常读写寄存器
	//1.0 SPI24R1芯片需要先读取一次 保证SPI正常之后再写入
	Int_SI24R1_Read_Buf(SI24R1_READ_REG + TX_ADDR, si24r1_rx_buff, TX_ADR_WIDTH);
	//1.1 写入发送地址
	Int_SI24R1_Write_Buf(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH);
	//1.2 读取同样的数据
	Int_SI24R1_Read_Buf(SI24R1_READ_REG + TX_ADDR, si24r1_rx_buff, TX_ADR_WIDTH);

	for(uint8_t i = 0; i < TX_ADR_WIDTH; i++)
	{
		if(si24r1_rx_buff[i] != TX_ADDRESS[i])
		{
			return 1;
		}
	}
	return 0;
}

void Int_SI24R1_Init(void)
{
	//上电之后芯片延迟 >100ms
	HAL_Delay(200);
	//校验检测
	while(Int_SI24R1_Check() == 1)
	{
		//每两次检测间隔10ms
		HAL_Delay(10);
	}
	// 设置默认状态为接收模式 => 每次发送数据的时候 切换到发送状态
	Int_SI24R1_RX_Mode();
	debug_printf("SI24R1 Init Success!\r\n");
}
