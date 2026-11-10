#ifndef RS_FILESYSTEM_H
#define RS_FILESYSTEM_H

#if defined(__GNUC__) && (__GNUC__ == 8) && (__GNUC_MINOR__ == 1)

#include <QString>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <string>
#include <system_error>

namespace fs {
class path {
public:
	path() = default;
	path(const std::string& p) : _path(p) {}
	path(const char* p) : _path(p ? p : "") {}
	std::string string() const { return _path; }
	std::string u8string() const { return _path; }
	operator std::string() const { return _path; }
private:
	std::string _path;
};

inline path u8path(const std::string& p) {
	return path(p);
}

inline bool exists(const path& p) {
	return QFileInfo::exists(QString::fromStdString(p.string()));
}
inline bool exists(const path& p, std::error_code& ec) noexcept {
	ec.clear();
	return exists(p);
}

inline bool create_directories(const std::string& p, std::error_code& ec) {
	ec.clear();
	QDir dir;
	bool ok = dir.mkpath(QString::fromStdString(p));
	if (!ok) ec = std::make_error_code(std::errc::io_error);
	return ok;
}
inline bool create_directories(const path& p, std::error_code& ec) {
	return create_directories(p.string(), ec);
}

inline uint64_t file_size(const path& p, std::error_code& ec) {
	ec.clear();
	QFileInfo info(QString::fromStdString(p.string()));
	if (!info.exists()) {
		ec = std::make_error_code(std::errc::no_such_file_or_directory);
		return 0;
	}
	return info.size();
}

inline bool remove(const path& p, std::error_code& ec) {
	ec.clear();
	QFile file(QString::fromStdString(p.string()));
	if (!file.exists()) return false;
	bool ok = file.remove();
	if (!ok) ec = std::make_error_code(std::errc::permission_denied);
	return ok;
}

inline void rename(const path& old_p, const path& new_p, std::error_code& ec) noexcept {
	ec.clear();
	QString qOld = QString::fromStdString(old_p.string());
	QString qNew = QString::fromStdString(new_p.string());

	if (!QFileInfo::exists(qOld)) {
		ec = std::make_error_code(std::errc::no_such_file_or_directory);
		return;
	}

	if (QFileInfo::exists(qNew) && !QFileInfo(qNew).isDir()) {
		QFile::remove(qNew);
	}

	QDir dir;
	if (!dir.rename(qOld, qNew)) {
		ec = std::make_error_code(std::errc::io_error);
	}
}
inline void rename(const path& old_p, const path& new_p) {
	std::error_code ec;
	rename(old_p, new_p, ec);
	if (ec) {
		throw std::system_error(ec, "fs::rename failed");
	}
}
}

#else

#include <filesystem>
namespace fs = std::filesystem;

#endif

#endif // RS_FILESYSTEM_H
