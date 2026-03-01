/****************************************************
 * author: xue
 * version: v1.0.1
 * modify:
 *     1. update queue len is dynamic
 *     2. update queue_len to 202
 * refrence:
 *     1. 
 ***************************************************/
#include "queue.h"
#include "cmd_filters.h"

#define QUEUE_LEN  202

uint32_t queue_buff[QUEUE_LEN] = { 0 };

int queue_len = 0;

// 队列的头
int8_t queue_front = 0;
// 队列的尾
int8_t queue_rear = 0;

void Queue_Init(void)
{
	queue_len = Cmd_Get_FC();
	if(queue_len < 10 || queue_len > 200)
	{
		queue_len = 10;
	}
	queue_len = queue_len + 1;
	Queue_Clear();
}

void Queue_Clear(void)
{
	queue_front = 0;
	queue_rear = 0;
}

int8_t Queue_IsFull(void)
{
//	return (queue_rear + 1) % QUEUE_LEN == queue_front;
	return (queue_rear + 1) % queue_len == queue_front;
}

int8_t Queue_IsEmpty(void)
{
	return queue_front == queue_rear;
}

uint8_t Queue_Size(void)
{
//	return (queue_rear - queue_front + QUEUE_LEN) % QUEUE_LEN;
	return (queue_rear - queue_front + queue_len) % queue_len;
}

void Queue_Push(int32_t value)
{
	if (Queue_IsFull()) {
		return;
	}
	queue_buff[queue_rear] = value;
//	queue_rear = (queue_rear + 1) % QUEUE_LEN;
	queue_rear = (queue_rear + 1) % queue_len;
}

int32_t Queue_Pop(void)
{
	int32_t value = queue_buff[queue_front];
//	queue_front = (queue_front + 1) % QUEUE_LEN;
	queue_front = (queue_front + 1) % queue_len;
	return value;
}
