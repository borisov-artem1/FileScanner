#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <atomic>
#include <future>
#include "../include/HashStorageImpl.h"
#include "../include/FileScannerImpl.h"
#include "../include/DirectoryScannerImpl.h"
#include "../include/ILoggerImpl.h"
#include "../include/ThreadPool.h"

namespace fs = std::filesystem;

class ScannerTest : public ::testing::Test {
protected:
    fs::path tempDir;

    void SetUp() override {
        tempDir = fs::temp_directory_path() / "scanner_test";
        fs::create_directories(tempDir);
    }

    void TearDown() override {
        if (fs::exists(tempDir)) {
            fs::remove_all(tempDir);
        }
    }

    fs::path createFile(const std::string& name, const std::string& content) {
        fs::path filePath = tempDir / name;
        std::ofstream out(filePath, std::ios::binary);
        out << content;
        out.close();
        return filePath;
    }
};


TEST_F(ScannerTest, HashStorage_LoadsHashes) {
    fs::path csvFile = createFile("hashes.csv", "d41d8cd98f00b204e9800998ecf8427e;Virus\n");

    HashStorageImpl hs(csvFile.string());
    EXPECT_TRUE(hs.contains("d41d8cd98f00b204e9800998ecf8427e"));
    EXPECT_EQ(hs.verdict("d41d8cd98f00b204e9800998ecf8427e"), "Virus -- INFECTED!!!");
    EXPECT_EQ(hs.verdict("unknown"), "Ok!!!");
}

TEST_F(ScannerTest, FileScanner_ComputesMD5) {
    fs::path file = createFile("test.txt", "hello");
    std::atomic<size_t> unprocessed{ 0 };

    FileScannerImpl fs;
    fs.load(file);
    auto md5 = fs.compute_MD5(unprocessed);

    ASSERT_TRUE(md5.has_value());
    EXPECT_EQ(md5.value(), "5d41402abc4b2a76b9719d911017c592"); // md5("hello")
    EXPECT_EQ(unprocessed, 0);
}

TEST_F(ScannerTest, DirectoryScanner_FindsFilesAndDirs) {
    fs::path subDir = tempDir / "sub";
    fs::create_directory(subDir);
    createFile("file1.txt", "abc");
    createFile("file2.txt", "def");

    DirectoryScannerImpl scanner(tempDir);

    auto files = scanner.getFiles();
    auto dirs = scanner.getDirectories();

    EXPECT_GE(files.size(), 2);
    EXPECT_GE(dirs.size(), 1);
    EXPECT_NE(std::find(dirs.begin(), dirs.end(), subDir), dirs.end());
}

TEST_F(ScannerTest, Logger_WritesLogs) {
    fs::path logFile = tempDir / "log.txt";
    ILoggerImpl logger(logFile);

    fs::path testFile = createFile("infected.exe", "virus");
    logger.logFile(testFile, "deadbeef", "Virus -- INFECTED!!!");
    logger.logError(testFile, "Access denied");

    std::ifstream in(logFile);
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    EXPECT_NE(content.find("infected.exe"), std::string::npos);
    EXPECT_NE(content.find("deadbeef"), std::string::npos);
    EXPECT_NE(content.find("Access denied"), std::string::npos);
}

TEST_F(ScannerTest, ThreadPool_ExecutesTasks) {
    ThreadPool pool(4);
    std::atomic<int> counter{ 0 };

    std::vector<std::future<void>> futures;
    for (int i = 0; i < 10; i++) {
        futures.push_back(pool.enqueue([&counter]() {
            counter++;
            }));
    }

    for (auto& f : futures) f.get();

    EXPECT_EQ(counter, 10);
}
