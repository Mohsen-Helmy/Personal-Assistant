#pragma once
#include "IScheduleRepository.h"
#include "../controllers/ReminderController.h"
#include "../models/Appointment.h"
#include "../models/Event.h"
#include "../models/Task.h"

// Wraps a schedule repository so reminders follow every edit and delete.
class ReminderSyncScheduleRepository final : public IScheduleRepository {
    IScheduleRepository& inner_;
    ReminderController& reminders_;

    static std::string dueAt(const ScheduledItems& item) {
        if (auto a = dynamic_cast<const Appointment*>(&item)) return item.getDate() + " " + a->getStartTime();
        if (auto e = dynamic_cast<const Event*>(&item)) return item.getDate() + " " + e->getTime();
        if (auto t = dynamic_cast<const Task*>(&item)) {
            if (t->getDueTime()) return item.getDate() + " " + *t->getDueTime();
        }
        return "";
    }

public:
    ReminderSyncScheduleRepository(IScheduleRepository& inner, ReminderController& reminders)
        : inner_(inner), reminders_(reminders) {}

    bool add(const ScheduledItems& item) override { return inner_.add(item); }

    bool update(const ScheduledItems& item) override {
        if (!inner_.update(item)) return false;
        const auto at = dueAt(item);
        if (at.empty()) reminders_.removeForItem(item.getUserId(), item.getId());
        else reminders_.reschedule(item.getUserId(), item.getId(), at, item.getTitle());
        return true;
    }

    bool remove(const std::string& id, const std::string& userId) override {
        if (!inner_.remove(id, userId)) return false;
        reminders_.removeForItem(userId, id);
        return true;
    }

    std::shared_ptr<ScheduledItems> findById(const std::string& id, const std::string& userId) const override {
        return inner_.findById(id, userId);
    }

    std::vector<std::shared_ptr<ScheduledItems>> findByUser(const std::string& userId) const override {
        return inner_.findByUser(userId);
    }
};
