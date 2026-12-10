#ifndef BASE_WINDOW_H
#define BASE_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class BaseWindow;
}
QT_END_NAMESPACE

/*!
 * \brief Base presentation-layer window: last name, first name, middle name,
 *        email, target file and the Save / Load / Update / Delete buttons.
 *
 * The window knows nothing about use cases, controllers or JSON. It only
 * emits signals with what the user typed and shows what it is given.
 * The connection to the application is made by BaseCoordinator.
 */
class BaseWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit BaseWindow(QWidget *parent = nullptr);
    ~BaseWindow() override;

    /*!
     * \brief Builds the form and connects the buttons. Call once after construction.
     * \return this window
     */
    BaseWindow *init();

    void setStatusText(const QString &text);
    QString statusText() const;

    void setFilePath(const QString &filePath);
    QString filePath() const;

public slots:
    void showPerson(const QString &lastName, const QString &firstName,
                    const QString &middleName, const QString &email);
    void showSaved(const QString &filePath);
    void showUpdated(const QString &filePath);
    void showDeleted(const QString &filePath);
    void showError(const QString &error);

signals:
    /*!
     * \brief Emitted when the Save button is pressed.
     */
    void saveRequested(const QString &lastName, const QString &firstName,
                       const QString &middleName, const QString &email,
                       const QString &filePath);

    /*!
     * \brief Emitted when the Load button is pressed.
     */
    void loadRequested(const QString &filePath);

    /*!
     * \brief Emitted when the Update button is pressed.
     */
    void updateRequested(const QString &lastName, const QString &firstName,
                         const QString &middleName, const QString &email,
                         const QString &filePath);

    /*!
     * \brief Emitted when the Delete button is pressed.
     */
    void deleteRequested(const QString &filePath);

private slots:
    void browseForFile();

private:
    Ui::BaseWindow *ui;
    bool m_initialized = false;
};

#endif // BASE_WINDOW_H
