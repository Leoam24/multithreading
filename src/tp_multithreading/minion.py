from manager import QueueClient


class Minion(QueueClient):
    def __init__(self):
        super().__init__()
        self.task = None

    def run(self):
        print("Minion: taches ??")
        while True:
            self.task = self.task_queue.get()
            print(f"Minion: Execution de la tache {self.task.identifier}")
            self.task.work()
            self.result_queue.put(self.task)


if __name__ == "__main__":
    minion = Minion()
    minion.run()
    