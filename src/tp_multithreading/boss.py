from manager import QueueClient
import sys
from pathlib import Path

sys.path.append(str(Path(__file__).resolve().parent.parent))

from task import Task

class Boss(QueueClient):
    def __init__(self, nb_tasks=5):
        super().__init__()
        self.tasks = [Task(identifier=i, size=500) for i in range(nb_tasks)]

    def run(self):
        for task in self.tasks:
            print(f"Boss: Envoi de la tache {task.identifier}")
            self.task_queue.put(task)

        for _ in self.tasks:
            result = self.result_queue.get()
            print(
                f"[Boss] Tache {result.identifier} terminee en {result.time:.4f}s"
            )


if __name__ == "__main__":
    boss = Boss(nb_tasks=5)
    boss.run()
    