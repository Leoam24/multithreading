from multiprocessing import Queue
from multiprocessing.managers import BaseManager

ADDRESS = ("127.0.0.1", 50000)
AUTHKEY = b"motdepassetresdiscret"


class QueueManager(BaseManager):
    pass


class QueueClient:
    def __init__(self):
        QueueManager.register("get_task_queue")
        QueueManager.register("get_result_queue")

        self.manager = QueueManager(address=ADDRESS, authkey=AUTHKEY)
        self.manager.connect()

        self.task_queue = self.manager.get_task_queue()
        self.result_queue = self.manager.get_result_queue()

    def get_task_queue(self):
        return self.task_queue

    def get_result_queue(self):
        return self.result_queue


if __name__ == "__main__":
    task_queue = Queue()
    result_queue = Queue()

    QueueManager.register("get_task_queue", callable=lambda: task_queue)
    QueueManager.register("get_result_queue", callable=lambda: result_queue)

    manager = QueueManager(address=ADDRESS, authkey=AUTHKEY)
    server = manager.get_server()
    print("Serveur demarre sur", ADDRESS)
    server.serve_forever()
    