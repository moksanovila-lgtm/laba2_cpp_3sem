import csv
import random
import os


FIRST_NAMES = ["Иван", "Пётр", "Сергей", "Алексей", "Дмитрий", "Андрей", "Михаил", "Николай", "Владимир", "Олег"]
MIDDLE_NAMES = ["Иванович", "Петрович", "Сергеевич", "Алексеевич", "Дмитриевич", "Андреевич", "Михайлович", "Николаевич", "Владимирович", "Олегович"]
LAST_NAMES = ["Иванов", "Петров", "Сидоров", "Смирнов", "Кузнецов", "Попов", "Васильев", "Соколов", "Михайлов", "Новиков"]

def generate_persons(n, seed=42):
    random.seed(seed)
    persons = set()
    
    while len(persons) < n:
        first = random.choice(FIRST_NAMES)
        middle = random.choice(MIDDLE_NAMES)
        last = random.choice(LAST_NAMES)
        year = random.randint(1950, 2005)
        
        key = (last, first, middle, year)
        persons.add(key)
    
    return list(persons)

def save_to_csv(persons, path):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    
    with open(path, 'w', newline='', encoding='utf-8') as f:
        writer = csv.writer(f)
        writer.writerow(["firstName", "middleName", "lastName", "birthYear"])
        for last, first, middle, year in persons:
            writer.writerow([first, middle, last, year])
    print(f"Создан {path}: {len(persons)} записей")

if __name__ == "__main__":
    max_n = 10000
    persons = generate_persons(max_n)
    
    save_to_csv(persons[:1000], "data/persons_1000.csv")
    save_to_csv(persons[:5000], "data/persons_5000.csv")
    save_to_csv(persons, "data/persons_10000.csv")