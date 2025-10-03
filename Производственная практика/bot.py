import logging
from datetime import datetime, timedelta, time
from sqlalchemy import create_engine, Column, Integer, String, DateTime, Boolean
from sqlalchemy.ext.declarative import declarative_base
from sqlalchemy.orm import sessionmaker
from telegram import Update, InlineKeyboardButton, InlineKeyboardMarkup, ReplyKeyboardMarkup, KeyboardButton
from telegram.ext import CommandHandler, Updater, CallbackContext, CallbackQueryHandler, ConversationHandler, MessageHandler, Filters

# Настройка логирования
logging.basicConfig(format='%(asctime)s - %(name)s - %(levelname)s - %(message)s', level=logging.INFO)
logger = logging.getLogger(__name__)

TOKEN = '7435160424:AAF8wloOnECBOJspJ0lfEzmVgSYYpUESxNQ'

# Настройка базы данных
Base = declarative_base()
engine = create_engine('sqlite:///tasks.db')
Session = sessionmaker(bind=engine)
session = Session()

class Task(Base):
    __tablename__ = 'tasks'
    id = Column(Integer, primary_key=True)
    user_id = Column(Integer, nullable=False)
    name = Column(String, nullable=False)
    due_date = Column(DateTime, nullable=False)
    is_repeating = Column(Boolean, default=False)
    repeat_interval = Column(String, nullable=True)

Base.metadata.create_all(engine)

# Определение состояний для ConversationHandler
ASK_TASK_ID, ASK_NEW_TASK_DATA, ASK_TASK_DATA = range(3)

def start(update: Update, context: CallbackContext) -> None:
    keyboard = [
        [InlineKeyboardButton("Добавить задачу", callback_data='add_task')],
        [InlineKeyboardButton("Просмотреть задачи", callback_data='view_tasks')],
        [InlineKeyboardButton("Редактировать задачу", callback_data='edit_task')],
        [InlineKeyboardButton("Удалить задачу", callback_data='delete_task')]
    ]
    reply_markup = InlineKeyboardMarkup(keyboard)
    update.message.reply_text('Привет! Я твой бот-планировщик задач. Выберите команду:', reply_markup=reply_markup)

def add_task(update: Update, context: CallbackContext) -> int:
    query = update.callback_query
    query.answer()
    query.message.reply_text('Введите новую задачу в формате: название; дата(гггг-мм-дд); время(чч:мм)')
    return ASK_TASK_DATA

def save_task(update: Update, context: CallbackContext) -> int:
    user_id = update.message.from_user.id
    task_info = update.message.text.strip()
    task_parts = task_info.split(';')
    if len(task_parts) < 3:
        update.message.reply_text('Пожалуйста, используйте формат: нназвание; дата(гггг-мм-дд); время(чч:мм)')
        return ASK_TASK_DATA

    task_name, task_date, task_time = task_parts[:3]
    task_name = task_name.strip()
    task_date = task_date.strip()
    task_time = task_time.strip()
    repeat_interval = task_parts[3].strip() if len(task_parts) == 4 else None

    try:
        due_date = datetime.strptime(f'{task_date} {task_time}', '%Y-%m-%d %H:%M')
    except ValueError as e:
        update.message.reply_text(f'Ошибка в формате даты или времени: {e}')
        return ASK_TASK_DATA

    new_task = Task(user_id=user_id, name=task_name, due_date=due_date, is_repeating=bool(repeat_interval), repeat_interval=repeat_interval)
    session.add(new_task)
    session.commit()

    update.message.reply_text(f'Задача "{task_name}" добавлена на {due_date}' + (f' с повторением: {repeat_interval}' if repeat_interval else ''))
    return ConversationHandler.END

def view_tasks(update: Update, context: CallbackContext) -> None:
    user_id = update.callback_query.from_user.id
    query = update.callback_query
    query.answer()
    
    tasks = session.query(Task).filter_by(user_id=user_id).all()

    if tasks:
        response = '\n'.join([f'ID: {task.id}, Задача: {task.name}, Время: {task.due_date}' for task in tasks])
    else:
        response = 'У вас нет задач.'

    query.message.reply_text(response)

def start_edit_task(update: Update, context: CallbackContext) -> int:
    user_id = update.callback_query.from_user.id
    query = update.callback_query
    query.answer()

    tasks = session.query(Task).filter_by(user_id=user_id).all()
    if not tasks:
        query.message.reply_text('У вас нет задач для редактирования.')
        return ConversationHandler.END

    task_list = '\n'.join([f'ID: {task.id}, Задача: {task.name}, Время: {task.due_date}' for task in tasks])
    query.message.reply_text(f'Ваши задачи:\n{task_list}\n\nВведите ID задачи, которую хотите редактировать:')

    return ASK_TASK_ID

def ask_new_task_data(update: Update, context: CallbackContext) -> int:
    user_id = update.message.from_user.id
    task_id = update.message.text.strip()

    try:
        task_id = int(task_id)
    except ValueError:
        update.message.reply_text('ID задачи должен быть числом. Попробуйте снова.')
        return ASK_TASK_ID

    task = session.query(Task).filter_by(id=task_id, user_id=user_id).first()

    if not task:
        update.message.reply_text('Задача не найдена. Попробуйте снова.')
        return ASK_TASK_ID

    context.user_data['task_id'] = task_id
    update.message.reply_text('Введите изменённую задачу в формате: название; дата(гггг-мм-дд); время(чч:мм)')
    
    return ASK_NEW_TASK_DATA

def edit_task(update: Update, context: CallbackContext) -> int:
    user_id = update.message.from_user.id
    task_id = context.user_data['task_id']
    task_info = update.message.text.strip()
    task_parts = task_info.split(';')
    if len(task_parts) < 3:
        update.message.reply_text('Пожалуйста, используйте формат: название; дата(гггг-мм-дд); время(чч:мм)')
        return ASK_NEW_TASK_DATA

    task_name, task_date, task_time = task_parts[:3]
    task_name = task_name.strip()
    task_date = task_date.strip()
    task_time = task_time.strip()
    repeat_interval = task_parts[3].strip() if len(task_parts) == 4 else None

    try:
        due_date = datetime.strptime(f'{task_date} {task_time}', '%Y-%m-%d %H:%M')
    except ValueError as e:
        update.message.reply_text(f'Ошибка в формате даты или времени: {e}')
        return ASK_NEW_TASK_DATA

    task = session.query(Task).filter_by(id=task_id, user_id=user_id).first()

    if task:
        task.name = task_name
        task.due_date = due_date
        task.is_repeating = bool(repeat_interval)
        task.repeat_interval = repeat_interval
        session.commit()

        update.message.reply_text(f'Задача с ID {task_id} обновлена.')
    else:
        update.message.reply_text('Задача не найдена.')

    return ConversationHandler.END

def start_delete_task(update: Update, context: CallbackContext) -> int:
    user_id = update.callback_query.from_user.id
    query = update.callback_query
    query.answer()

    tasks = session.query(Task).filter_by(user_id=user_id).all()
    if not tasks:
        query.message.reply_text('У вас нет задач для удаления.')
        return ConversationHandler.END

    task_list = '\n'.join([f'ID: {task.id}, Задача: {task.name}, Время: {task.due_date}' for task in tasks])
    query.message.reply_text(f'Ваши задачи:\n{task_list}\n\nВведите ID задачи, которую хотите удалить:')

    return ASK_TASK_ID

def delete_task(update: Update, context: CallbackContext) -> int:
    user_id = update.message.from_user.id
    task_id = update.message.text.strip()

    try:
        task_id = int(task_id)
    except ValueError:
        update.message.reply_text('ID задачи должен быть числом. Попробуйте снова.')
        return ASK_TASK_ID

    task = session.query(Task).filter_by(id=task_id, user_id=user_id).first()

    if task:
        session.delete(task)
        session.commit()
        update.message.reply_text(f'Задача с ID {task_id} удалена.')
    else:
        update.message.reply_text('Задача не найдена.')

    return ConversationHandler.END

def send_reminders(context: CallbackContext) -> None:
    now = datetime.utcnow()
    tasks = session.query(Task).filter(Task.due_date > now, Task.due_date <= now + timedelta(minutes=5)).all()

    for task in tasks:
        context.bot.send_message(chat_id=task.user_id, text=f'Напоминание: {task.name} в {task.due_date}')
        task.last_notified = now
        session.commit()

def send_daily_reminders(context: CallbackContext) -> None:
    now = datetime.utcnow()
    end_of_day = datetime.combine(now.date(), time.max)
    tasks = session.query(Task).filter(Task.due_date >= now, Task.due_date <= end_of_day).all()

    for task in tasks:
        context.bot.send_message(chat_id=task.user_id, text=f'Сегодня у вас задача: {task.name} в {task.due_date}')

def cancel(update: Update, context: CallbackContext) -> int:
    update.message.reply_text('Операция отменена.')
    return ConversationHandler.END

def main() -> None:
    updater = Updater(TOKEN)
    dispatcher = updater.dispatcher

    job_queue = updater.job_queue
    job_queue.run_daily(send_daily_reminders, time=time(7, 0))
    job_queue.run_repeating(send_reminders, interval=timedelta(minutes=1))

    start_handler = CommandHandler('start', start)

    add_task_handler = ConversationHandler(
        entry_points=[CallbackQueryHandler(add_task, pattern='^add_task$')],
        states={
            ASK_TASK_DATA: [MessageHandler(Filters.text & ~Filters.command, save_task)],
        },
        fallbacks=[CommandHandler('cancel', cancel)]
    )

    view_tasks_handler = CallbackQueryHandler(view_tasks, pattern='^view_tasks$')
    edit_task_handler = CallbackQueryHandler(start_edit_task, pattern='^edit_task$')
    delete_task_handler = CallbackQueryHandler(start_delete_task, pattern='^delete_task$')

    edit_task_conversation_handler = ConversationHandler(
        entry_points=[edit_task_handler],
        states={
            ASK_TASK_ID: [MessageHandler(Filters.text & ~Filters.command, ask_new_task_data)],
            ASK_NEW_TASK_DATA: [MessageHandler(Filters.text & ~Filters.command, edit_task)],
        },
        fallbacks=[CommandHandler('cancel', cancel)]
    )

    delete_task_conversation_handler = ConversationHandler(
        entry_points=[delete_task_handler],
        states={
            ASK_TASK_ID: [MessageHandler(Filters.text & ~Filters.command, delete_task)],
        },
        fallbacks=[CommandHandler('cancel', cancel)]
    )

    dispatcher.add_handler(start_handler)
    dispatcher.add_handler(add_task_handler)
    dispatcher.add_handler(view_tasks_handler)
    dispatcher.add_handler(edit_task_conversation_handler)
    dispatcher.add_handler(delete_task_conversation_handler)

    updater.start_polling()
    updater.idle()

if __name__ == '__main__':
    main()
