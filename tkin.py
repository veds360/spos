import tkinter as tk
from tkinter import messagebox

# ----------------- App Setup -----------------
root = tk.Tk()
root.title("Simple To-Do App")
root.geometry("400x400")

# Global task list
tasks = []

# ----------------- Functions -----------------
def show_frame(frame):
    frame.tkraise()

def add_task():
    task = task_entry.get().strip()
    if task:
        tasks.append(task)
        task_entry.delete(0, tk.END)
        messagebox.showinfo("Success", "Task added!")
        update_task_list()
        show_frame(home_frame)
    else:
        messagebox.showwarning("Input Error", "Please enter a task.")

def delete_task():
    selected = listbox.curselection()
    if selected:
        task = listbox.get(selected)
        tasks.remove(task)
        update_task_list()
        messagebox.showinfo("Deleted", f"Task '{task}' deleted.")
    else:
        messagebox.showwarning("Selection Error", "Select a task to delete.")

def update_task_list():
    listbox.delete(0, tk.END)
    for t in tasks:
        listbox.insert(tk.END, t)

# ----------------- Frames -----------------
home_frame = tk.Frame(root)
add_frame = tk.Frame(root)
about_frame = tk.Frame(root)

for frame in (home_frame, add_frame, about_frame):
    frame.grid(row=0, column=0, sticky='nsew')

# ----------------- Home Page -----------------
tk.Label(home_frame, text="Your Tasks", font=("Helvetica", 16)).pack(pady=10)
listbox = tk.Listbox(home_frame, width=40, height=10)
listbox.pack(pady=5)

tk.Button(home_frame, text="Add Task", width=15, command=lambda: show_frame(add_frame)).pack(pady=5)
tk.Button(home_frame, text="Delete Task", width=15, command=delete_task).pack(pady=5)
tk.Button(home_frame, text="About", width=15, command=lambda: show_frame(about_frame)).pack(pady=5)

# ----------------- Add Task Page -----------------
tk.Label(add_frame, text="Add New Task", font=("Helvetica", 16)).pack(pady=10)
task_entry = tk.Entry(add_frame, width=30)
task_entry.pack(pady=5)
tk.Button(add_frame, text="Save Task", width=15, command=add_task).pack(pady=5)
tk.Button(add_frame, text="Back", width=15, command=lambda: show_frame(home_frame)).pack(pady=5)

# ----------------- About Page -----------------
tk.Label(about_frame, text="About", font=("Helvetica", 16)).pack(pady=10)
tk.Label(about_frame, text="Simple To-Do App\nCreated with Tkinter\nFollow HCI Principles!", justify='center').pack(pady=10)
tk.Button(about_frame, text="Back", width=15, command=lambda: show_frame(home_frame)).pack(pady=10)

# ----------------- Start App -----------------
show_frame(home_frame)
root.mainloop()
