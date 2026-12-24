/**
 * @file obj_loader.cpp
 * @brief 基础 OBJ 几何读取：v、vt、vn 与面角点索引。
 */

#include "obj_loader.h"

#include <fstream>
#include <sstream>
#include <string>
#include <utility>

namespace gallery
{
    namespace
    {
        /**
         * @brief 严格解析整个 token 为一个整数（不接受尾部多余字符）。
         * @return 成功时写入 index 并返回 true；空串、非数字或越界时返回 false。
         */
        bool parseObjIndex(const std::string& token, int& index)
        {
            if (token.empty())
                return false;
            try
            {
                std::size_t consumed = 0;
                const int value = std::stoi(token, &consumed);
                if (consumed != token.size())
                    return false;
                index = value;
                return true;
            }
            catch (...)
            {
                return false;
            }
        }

        /**
         * @brief 把 OBJ 索引转换为从 0 开始的数组下标。
         *
         * 正索引按 1 起计数；负索引相对当前数组长度，例如 -1 表示最后一个。
         * 0 或超出当前范围的负索引视为非法。
         */
        bool resolveIndex(int rawIndex, int count, int& resolved)
        {
            if (rawIndex > 0)
            {
                resolved = rawIndex - 1;
                return true;
            }
            if (rawIndex < 0)
            {
                resolved = count + rawIndex;
                return resolved >= 0;
            }
            return false;
        }

        /**
         * @brief 解析面 token 的四种常见形式，并填入 FaceCorner。
         *
         * 形式包括 v、v/vt、v//vn、v/vt/vn。负索引使用解析时的数组长度；
         * 正索引（是否超出最终长度）会在整个文件读完后统一验证。
         * 缺少的 vt/vn 保持 -1。
         *
         * @param positionCount 当前已读到的顶点数。
         * @param texcoordCount 当前已读到的纹理坐标数。
         * @param normalCount   当前已读到的法线数。
         */
        bool parseFaceCorner(const std::string& token, int positionCount, int texcoordCount, int normalCount,
                             FaceCorner& corner)
        {
            if (token.empty())
                return false;

            const std::size_t slash1 = token.find('/');
            const std::size_t slash2 = (slash1 == std::string::npos)
                ? std::string::npos
                : token.find('/', slash1 + 1);

            const std::string positionToken = token.substr(0, slash1);
            int rawPosition = 0;
            if (!parseObjIndex(positionToken, rawPosition) ||
                !resolveIndex(rawPosition, positionCount, corner.position))
            {
                return false;
            }

            if (slash1 == std::string::npos)
                return true;

            const std::string texcoordToken = token.substr(
                slash1 + 1,
                (slash2 == std::string::npos) ? std::string::npos : slash2 - slash1 - 1);
            if (!texcoordToken.empty())
            {
                int rawTexcoord = 0;
                if (!parseObjIndex(texcoordToken, rawTexcoord) ||
                    !resolveIndex(rawTexcoord, texcoordCount, corner.texcoord))
                {
                    return false;
                }
            }

            if (slash2 != std::string::npos)
            {
                const std::string normalToken = token.substr(slash2 + 1);
                if (!normalToken.empty())
                {
                    int rawNormal = 0;
                    if (!parseObjIndex(normalToken, rawNormal) ||
                        !resolveIndex(rawNormal, normalCount, corner.normal))
                    {
                        return false;
                    }
                }
            }
            return true;
        }
    }

    /**
     * @brief 读取 OBJ 的几何部分。
     *
     * 文件逐行处理：v/vt/vn 追加到对应属性数组；f 解析为 Face 并保留每个
     * 角点的 position/normal/texcoord 索引；其余关键字（如 o、g、usemtl、
     * mtllib、s）直接忽略。索引在解析后统一验证，避免正索引引用后续定义的
     * 属性时有遗漏。没有 vn 时自动生成平滑法线。
     */
    bool loadObj(const std::string& path, Mesh& outMesh)
    {
        std::ifstream input(path);
        if (!input)
            return false;

        Mesh mesh;
        std::string line;
        while (std::getline(input, line))
        {
            std::istringstream stream(line);
            std::string keyword;
            if (!(stream >> keyword) || keyword.empty() || keyword[0] == '#')
                continue;

            if (keyword == "v")
            {
                Vec3 position;
                if (!(stream >> position.x >> position.y >> position.z))
                    return false;
                mesh.positions.push_back(position);
            }
            else if (keyword == "vt")
            {
                Vec2 texcoord;
                if (!(stream >> texcoord.x >> texcoord.y))
                    return false;
                mesh.texcoords.push_back(texcoord);
            }
            else if (keyword == "vn")
            {
                Vec3 normal;
                if (!(stream >> normal.x >> normal.y >> normal.z))
                    return false;
                mesh.normals.push_back(normal);
            }
            else if (keyword == "f")
            {
                Face face;
                std::string token;
                while (stream >> token)
                {
                    if (!token.empty() && token[0] == '#')
                        break;

                    FaceCorner corner;
                    if (!parseFaceCorner(
                            token,
                            static_cast<int>(mesh.positions.size()),
                            static_cast<int>(mesh.texcoords.size()),
                            static_cast<int>(mesh.normals.size()),
                            corner))
                    {
                        return false;
                    }
                    face.corners.push_back(corner);
                }

                if (face.corners.size() < 3)
                    return false;
                mesh.faces.push_back(std::move(face));
            }
        }

        if (mesh.faces.empty())
            return false;

        // 统一验证：正索引可能引用稍后才出现的 v/vt/vn，必须在全文读完后检查。
        for (const Face& face : mesh.faces)
        {
            for (const FaceCorner& corner : face.corners)
            {
                if (corner.position < 0 ||
                    static_cast<std::size_t>(corner.position) >= mesh.positions.size())
                {
                    return false;
                }
                if (corner.texcoord >= 0 &&
                    static_cast<std::size_t>(corner.texcoord) >= mesh.texcoords.size())
                {
                    return false;
                }
                if (corner.normal >= 0 &&
                    static_cast<std::size_t>(corner.normal) >= mesh.normals.size())
                {
                    return false;
                }
            }
        }

        // 文件完全没有提供法线时，补一套按位置合并的平滑法线。
        if (mesh.normals.empty())
            computeSmoothNormals(mesh);

        outMesh = std::move(mesh);
        return true;
    }
}
