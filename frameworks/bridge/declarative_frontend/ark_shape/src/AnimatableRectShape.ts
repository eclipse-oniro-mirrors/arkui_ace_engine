/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

interface AnimatableRectShapeOptions extends ShapeSize {
    radius?: number | string | Array<number | string>;
}

declare class __AnimatableRectShape__<T> {
    constructor(options: AnimatableRectShapeOptions);
    width(width: string | number): T;
    height(height: string | number): T;
    size(size: SizeOptions): T;
    offset(offset: Position): T;
    fill(color: number | string): T;
    position(position: Position): T;
    radiusWidth(rWidth: number | string): T;
    radiusHeight(rHeight: number | string): T;
    radius(radius: number | string | Array<number | string>): T;
}

class AnimatableRectShape extends __AnimatableRectShape__<AnimatableRectShape> {
    constructor(options: AnimatableRectShapeOptions) {
        super(options);
    }

    width(width: string | number): AnimatableRectShape {
        return super.width(width);
    }

    height(height: string | number): AnimatableRectShape {
        return super.height(height);
    }

    size(size: SizeOptions): AnimatableRectShape {
        return super.size(size);
    }

    offset(offset: Position): AnimatableRectShape {
        return super.offset(offset);
    }

    fill(color: string | number): AnimatableRectShape {
        return super.fill(color);
    }

    position(position: Position): AnimatableRectShape {
        return super.position(position);
    }

    radiusWidth(rWidth: number | string): AnimatableRectShape {
        return super.radiusWidth(rWidth);
    }

    radiusHeight(rHeight: number | string): AnimatableRectShape {
        return super.radiusHeight(rHeight);
    }

    radius(radius: number | string | Array<number | string>): AnimatableRectShape {
        return super.radius(radius);
    }
}

