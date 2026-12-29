/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { Callback } from '@ohos.base';

export default namespace mediaquery {
    loadLibrary("mediaquery_ani");
    export default interface MediaQueryResult {
        readonly matches: boolean;
        readonly media: string;
    }
    class Result implements MediaQueryResult {
        readonly matches: boolean;
        readonly media: string;
        constructor(matches: boolean, media: string) {
           this.matches = matches;
           this.media = media;
        }
    }
    class MediaQueryListenerCleaner {
        private ptr: long = 0;
        constructor(ptr: long) {
            this.ptr = ptr;
        }
        clean(): void {
            if (this.ptr != 0) {
                MediaQueryListener.nativeDestroy(this.ptr);
                this.ptr = 0;
            }
        }
    }
    export function callback(cleaner: MediaQueryListenerCleaner): void {
        cleaner.clean()
    }

    let destroyRegister: FinalizationRegistry<MediaQueryListenerCleaner> =
        new FinalizationRegistry<MediaQueryListenerCleaner>(callback)
    let unregisterToken: object = new object()

    export class MediaQueryListener {
        private nativeSerializerResult:long = 0;
        private cleaner: MediaQueryListenerCleaner | null = null;
        constructor(serializerResult:long) {
            if(this.nativeSerializerResult == 0){
                this.nativeSerializerResult = serializerResult;
                this.registerCleaner(serializerResult);
            }
        }
        registerCleaner(ptr: long): void {
            this.cleaner = new MediaQueryListenerCleaner(ptr);
            destroyRegister.register(this, this.cleaner!, unregisterToken);
        }
        unregisterCleaner(): void {
            destroyRegister.unregister(unregisterToken);
        }
        static native nativeDestroy(ptr: long): void;
        public native onChange(callback: Callback<MediaQueryResult>): void;
        public native offChange(callback?: Callback<MediaQueryResult>): void
    }
    export native function matchMediaSync(condition: string): MediaQueryListener;
}