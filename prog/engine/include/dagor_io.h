// ============================================================================
// Dagor Engine 2.0 (Gaijin Entertainment / Lada Racing Club)
// I/O & DataBlock (.blk) Subsystem Header: Streaming & Config System
// ============================================================================

#pragma once

#include "dagor_types.h"
#include "dagor_math.h"
#include "../recovery/foundation_datablock.h"
#include <string>
#include <vector>
#include <map>
#include <memory>

// Stream Interfaces
class IGenLoad {
public:
    virtual ~IGenLoad() {}
    virtual int read(void* ptr, int size) = 0;
    virtual int seekrel(int offset) = 0;
    virtual int seekto(int pos) = 0;
    virtual int tell() = 0;
    virtual int length() = 0;
    virtual bool eof() = 0;
};

class IGenSave {
public:
    virtual ~IGenSave() {}
    virtual int write(const void* ptr, int size) = 0;
    virtual int seekrel(int offset) = 0;
    virtual int seekto(int pos) = 0;
    virtual int tell() = 0;
};

// File Stream Implementations
class FullFileLoad : public IGenLoad {
public:
    FullFileLoad(const char* filename);
    virtual ~FullFileLoad();

    bool isOpen() const { return fp != nullptr; }
    virtual int read(void* ptr, int size) override;
    virtual int seekrel(int offset) override;
    virtual int seekto(int pos) override;
    virtual int tell() override;
    virtual int length() override;
    virtual bool eof() override;

private:
    FILE* fp;
    int fileLen;
};

class FullFileSave : public IGenSave {
public:
    FullFileSave(const char* filename);
    virtual ~FullFileSave();

    bool isOpen() const { return fp != nullptr; }
    virtual int write(const void* ptr, int size) override;
    virtual int seekrel(int offset) override;
    virtual int seekto(int pos) override;
    virtual int tell() override;

private:
    FILE* fp;
};

// Memory Stream Implementation
class MemoryLoadCB : public IGenLoad {
public:
    MemoryLoadCB(const void* mem, int size);
    virtual ~MemoryLoadCB() {}

    virtual int read(void* ptr, int size) override;
    virtual int seekrel(int offset) override;
    virtual int seekto(int pos) override;
    virtual int tell() override;
    virtual int length() override;
    virtual bool eof() override;

private:
    const uint8_t* buffer;
    int bufferSize;
    int curPos;
};

// ============================================================================
// DataBlock - Gaijin Dagor Engine Hierarchical Property Block (.blk)
// ============================================================================
class DataBlock {
public:
    enum ParamType {
        TYPE_NONE = 0,
        TYPE_STRING,
        TYPE_INT,
        TYPE_REAL,
        TYPE_POINT2,
        TYPE_POINT3,
        TYPE_POINT4,
        TYPE_MATRIX,
        TYPE_BOOL,
        TYPE_E3DCOLOR,
        TYPE_IPOINT2,
        TYPE_IPOINT3
    };

    struct Param {
        std::string name;
        ParamType type;
        union {
            int intVal;
            float realVal;
            bool boolVal;
            E3DCOLOR colorVal;
        };
        std::string strVal;
        Point2 pt2Val;
        Point3 pt3Val;
        Point4 pt4Val;
        TMatrix matVal;
        lrc::foundation::IntVector2 intPt2Val{};
        lrc::foundation::IntVector3 intPt3Val{};

        Param() : type(TYPE_NONE), intVal(0) {}
    };

    DataBlock();
    DataBlock(const char* name);
    using FoundationBlock = lrc::foundation::DataBlock;
    // Borrowed view: the Foundation block must outlive this facade. Child views
    // become invalid when their owner resets, loads or removes their subtree.
    explicit DataBlock(FoundationBlock& block);
    ~DataBlock();
    DataBlock(const DataBlock&) = delete;
    DataBlock& operator=(const DataBlock&) = delete;

    const char* getName() const;
    void setName(const char* name);

    const FoundationBlock& foundationBlock() const noexcept { return *block_; }
    // Taking a mutable backend invalidates cached legacy views. Callers must
    // also discard views before a later mutation through a retained reference.
    FoundationBlock& foundationBlock();

    // Loading & Saving
    bool load(const char* filename);
    bool save(const char* filename) const;
    bool loadFromText(const char* text, int len = -1);
    bool saveToText(std::string& out, int indentLevel = 0) const;
    bool load(IGenLoad& stream);
    bool save(IGenSave& stream) const;
    void reset();

    // Block hierarchy
    int blockCount() const { return block_->BlockCount(); }
    DataBlock* getBlock(int index);
    const DataBlock* getBlock(int index) const;
    DataBlock* getBlockByName(const char* name);
    const DataBlock* getBlockByName(const char* name) const;
    DataBlock* addBlock(const char* name);
    bool removeBlock(const char* name);

    // Parameter accessors follow Foundation's strict first-name/type lookup.
    int paramCount() const { return block_->ParamCount(); }
    const Param* getParam(int index) const;
    int findParam(const char* name) const;

    const char* getStr(const char* name, const char* def = "") const;
    int         getInt(const char* name, int def = 0) const;
    float       getReal(const char* name, float def = 0.0f) const;
    bool        getBool(const char* name, bool def = false) const;
    Point2      getPoint2(const char* name, const Point2& def = Point2(0,0)) const;
    Point3      getPoint3(const char* name, const Point3& def = Point3(0,0,0)) const;
    Point4      getPoint4(const char* name, const Point4& def = Point4(0,0,0,0)) const;
    TMatrix     getMatrix(const char* name, const TMatrix& def = TMatrix::IDENT) const;
    E3DCOLOR    getE3dcolor(const char* name, E3DCOLOR def = 0xFFFFFFFF) const;

    // Set updates the first match of the same type, otherwise appends, matching
    // Foundation. It does not silently replace a parameter of another type.
    void setStr(const char* name, const char* val);
    void setInt(const char* name, int val);
    void setReal(const char* name, float val);
    void setBool(const char* name, bool val);
    void setPoint2(const char* name, const Point2& val);
    void setPoint3(const char* name, const Point3& val);
    void setPoint4(const char* name, const Point4& val);
    void setMatrix(const char* name, const TMatrix& val);
    void setE3dcolor(const char* name, E3DCOLOR val);

private:
    DataBlock* wrapChild(FoundationBlock* child) const;
    void invalidateViews();
    bool loadBytes(const char* bytes, int length, const char* sourceName);

    // Foundation owns the only parameter tree. The other containers cache
    // global API views; they are not a second DataBlock implementation.
    std::unique_ptr<FoundationBlock> ownedBlock_;
    FoundationBlock* block_;
    mutable std::vector<Param> params_;
    mutable std::vector<std::unique_ptr<DataBlock>> subBlocks_;
};
