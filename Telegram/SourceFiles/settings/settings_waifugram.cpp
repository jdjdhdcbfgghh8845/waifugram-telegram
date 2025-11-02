/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "settings/settings_waifugram.h"

#include "settings/settings_common.h"
#include "settings/settings_common_session.h"
#include "ui/vertical_list.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/continuous_sliders.h"
#include "ui/wrap/slide_wrap.h"
#include "ui/wrap/vertical_layout.h"
#include "boxes/confirm_box.h"
#include "core/application.h"
#include "main/main_session.h"
#include "main/main_session_settings.h"
#include "window/window_session_controller.h"
#include "lang/lang_keys.h"
#include "styles/style_settings.h"
#include "styles/style_menu_icons.h"
#include "styles/style_boxes.h"

namespace Settings {
namespace {

class WaifuGram : public AbstractSection {
public:
	WaifuGram(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;
	[[nodiscard]] Type id() const override;

private:
	void setupContent();
	void setupDeletedMessages(not_null<Ui::VerticalLayout*> container);
	void setupPremiumVisual(not_null<Ui::VerticalLayout*> container);
	void setupSpamCommand(not_null<Ui::VerticalLayout*> container);

	const not_null<Window::SessionController*> _controller;

};

WaifuGram::WaifuGram(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: AbstractSection(parent)
, _controller(controller) {
	setupContent();
}

rpl::producer<QString> WaifuGram::title() {
	return rpl::single(QString("WaifuGram"));
}

Type WaifuGram::id() const {
	return WaifuGramId();
}

void WaifuGram::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);

	// Заголовок секции
	Ui::AddSubsectionTitle(content, rpl::single(QString("WaifuGram Settings")));

	setupDeletedMessages(content);
	setupPremiumVisual(content);
	setupSpamCommand(content);

	Ui::ResizeFitChild(this, content);
}

void WaifuGram::setupDeletedMessages(not_null<Ui::VerticalLayout*> container) {
	
	// Настройки удаленных сообщений
	Ui::AddSkip(container);
	
	const auto showDeletedToggle = container->add(
		object_ptr<Ui::Checkbox>(
			container,
			QString("Показывать удаленные сообщения"),
			Core::App().settings().showDeletedMessages(),
			st::defaultCheckbox),
		st::settingsCheckboxPadding);

	showDeletedToggle->checkedChanges(
	) | rpl::start_with_next([=](bool checked) {
		Core::App().settings().setShowDeletedMessages(checked);
		Core::App().saveSettingsDelayed();
	}, showDeletedToggle->lifetime());

	// Настройка маркировки удаленных сообщений
	const auto markingOptions = container->add(
		object_ptr<Ui::SlideWrap<Ui::VerticalLayout>>(
			container,
			object_ptr<Ui::VerticalLayout>(container)));
	
	const auto markingContent = markingOptions->entity();
	
	Ui::AddSkip(markingContent);
	
	const auto strikethroughToggle = markingContent->add(
		object_ptr<Ui::Checkbox>(
			markingContent,
			QString("Зачеркивать удаленные сообщения"),
			Core::App().settings().deletedMessagesStrikethrough(),
			st::defaultCheckbox),
		st::settingsCheckboxPadding);

	const auto redColorToggle = markingContent->add(
		object_ptr<Ui::Checkbox>(
			markingContent,
			QString("Красный цвет для удаленных сообщений"),
			Core::App().settings().deletedMessagesRedColor(),
			st::defaultCheckbox),
		st::settingsCheckboxPadding);

	const auto prefixToggle = markingContent->add(
		object_ptr<Ui::Checkbox>(
			markingContent,
			QString("Добавлять префикс '[УДАЛЕНО]'"),
			Core::App().settings().deletedMessagesPrefix(),
			st::defaultCheckbox),
		st::settingsCheckboxPadding);

	// Показывать/скрывать опции маркировки в зависимости от основной настройки
	markingOptions->toggleOn(showDeletedToggle->checkedValue());

	strikethroughToggle->checkedChanges(
	) | rpl::start_with_next([=](bool checked) {
		Core::App().settings().setDeletedMessagesStrikethrough(checked);
		Core::App().saveSettingsDelayed();
	}, strikethroughToggle->lifetime());

	redColorToggle->checkedChanges(
	) | rpl::start_with_next([=](bool checked) {
		Core::App().settings().setDeletedMessagesRedColor(checked);
		Core::App().saveSettingsDelayed();
	}, redColorToggle->lifetime());

	prefixToggle->checkedChanges(
	) | rpl::start_with_next([=](bool checked) {
		Core::App().settings().setDeletedMessagesPrefix(checked);
		Core::App().saveSettingsDelayed();
	}, prefixToggle->lifetime());

	Ui::AddSkip(container);
	Ui::AddDivider(container);
}

void WaifuGram::setupPremiumVisual(not_null<Ui::VerticalLayout*> container) {
	
	Ui::AddSkip(container);
	Ui::AddSubsectionTitle(container, rpl::single(QString("Премиум функции")));
	
	const auto premiumToggle = container->add(
		object_ptr<Ui::Checkbox>(
			container,
			QString("Показывать премиум статус (визуально)"),
			Core::App().settings().fakePremiumEnabled(),
			st::defaultCheckbox),
		st::settingsCheckboxPadding);

	premiumToggle->checkedChanges(
	) | rpl::start_with_next([=](bool checked) {
		Core::App().settings().setFakePremiumEnabled(checked);
		Core::App().saveSettingsDelayed();
		
		// Показать уведомление
		_controller->showToast(checked 
			? QString("Премиум статус включен") 
			: QString("Премиум статус отключен"));
	}, premiumToggle->lifetime());

	// Информация о функции
	const auto infoLabel = container->add(
		object_ptr<Ui::FlatLabel>(
			container,
			QString("Эта функция добавляет визуальные элементы премиум аккаунта, "
					"но не дает реальных премиум возможностей."),
			st::boxLabel),
		st::settingsCheckboxPadding);

	Ui::AddSkip(container);
}

void WaifuGram::setupSpamCommand(not_null<Ui::VerticalLayout*> container) {
	Ui::AddSkip(container);
	Ui::AddSubsectionTitle(container, rpl::single(QString("Спам команды")));
	
	const auto spamToggle = container->add(
		object_ptr<Ui::Checkbox>(
			container,
			QString("Включить команду .s для спама"),
			Core::App().settings().spamCommandEnabled(),
			st::defaultCheckbox),
		st::settingsCheckboxPadding);

	spamToggle->checkedChanges(
	) | rpl::start_with_next([=](bool checked) {
		Core::App().settings().setSpamCommandEnabled(checked);
		Core::App().saveSettingsDelayed();
		
		_controller->showToast(checked 
			? QString("Спам команда включена") 
			: QString("Спам команда отключена"));
	}, spamToggle->lifetime());

	// Настройка максимального количества сообщений
	const auto maxCountWrap = container->add(
		object_ptr<Ui::SlideWrap<Ui::VerticalLayout>>(
			container,
			object_ptr<Ui::VerticalLayout>(container)));
	
	const auto maxCountContent = maxCountWrap->entity();
	
	Ui::AddSkip(maxCountContent);
	
	const auto maxCountLabel = maxCountContent->add(
		object_ptr<Ui::FlatLabel>(
			maxCountContent,
			QString("Максимальное количество сообщений: %1").arg(
				Core::App().settings().spamCommandMaxCount()),
			st::boxLabel),
		st::settingsCheckboxPadding);

	// Слайдер для настройки максимального количества
	const auto sliderContainer = maxCountContent->add(
		object_ptr<Ui::FixedHeightWidget>(
			maxCountContent,
			st::defaultSlider.seekSize.height() + st::settingsSlider.labelStyle.font->height),
		st::settingsScalePadding);
	
	const auto slider = Ui::CreateChild<Ui::MediaSlider>(
		sliderContainer,
		st::settingsScale);
	slider->resize(sliderContainer->width() - st::settingsScalePadding.left() - st::settingsScalePadding.right(), st::defaultSlider.seekSize.height());
	slider->setPseudoDiscrete(
		51,
		[](int index) { return index; },
		Core::App().settings().spamCommandMaxCount(),
		[=](int count) {
			Core::App().settings().setSpamCommandMaxCount(count);
			Core::App().saveSettingsDelayed();
			maxCountLabel->setText(QString("Максимальное количество сообщений: %1").arg(count));
		});

	sliderContainer->widthValue(
	) | rpl::start_with_next([=](int width) {
		slider->resizeToWidth(width - st::settingsScalePadding.left() - st::settingsScalePadding.right());
		slider->moveToLeft(st::settingsScalePadding.left(), st::settingsScalePadding.top());
	}, slider->lifetime());

	// Показывать/скрывать настройки в зависимости от основной настройки
	maxCountWrap->toggleOn(spamToggle->checkedValue());

	// Информация о команде
	const auto infoLabel = container->add(
		object_ptr<Ui::FlatLabel>(
			container,
			QString("Используйте команду .s \"число\" \"текст\" для отправки множественных сообщений.\n"
					"Например: .s \"5\" \"Привет!\" отправит \"Привет!\" 5 раз."),
			st::boxLabel),
		st::settingsCheckboxPadding);

	Ui::AddSkip(container);
	Ui::AddDivider(container);
}

} // namespace

template <>
struct SectionFactory<WaifuGram> : AbstractSectionFactory {
	object_ptr<AbstractSection> create(
		not_null<QWidget*> parent,
		not_null<Window::SessionController*> controller,
		rpl::producer<> showFinished) override {
		return object_ptr<WaifuGram>(parent, controller);
	}
};

Type WaifuGramId() {
	return std::make_shared<SectionFactory<WaifuGram>>();
}

} // namespace Settings
